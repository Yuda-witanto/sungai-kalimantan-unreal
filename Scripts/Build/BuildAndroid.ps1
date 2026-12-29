[CmdletBinding()]
param(
    [ValidateSet("Development", "Shipping")]
    [string] $Configuration = "Development"
)

$ErrorActionPreference = "Stop"
$scriptDirectory = Split-Path -Parent $MyInvocation.MyCommand.Path
$repositoryRoot = (Resolve-Path (Join-Path $scriptDirectory "../..")).Path
$project = Join-Path $repositoryRoot "SungaiKalimantan.uproject"
$ueRoot = $env:UE_ROOT
$sdkRoot = if ($env:ANDROID_SDK_ROOT) { $env:ANDROID_SDK_ROOT } else { $env:ANDROID_HOME }
$ndkRoot = if ($env:ANDROID_NDK_ROOT) { $env:ANDROID_NDK_ROOT } else { $env:NDKROOT }
$javaRoot = $env:JAVA_HOME

function Assert-Directory([string] $Path, [string] $Name) {
    if ([string]::IsNullOrWhiteSpace($Path) -or -not (Test-Path -LiteralPath $Path -PathType Container)) {
        throw "$Name is missing or does not point to a directory."
    }
}

if ([string]::IsNullOrWhiteSpace($ueRoot)) {
    throw "Set UE_ROOT to the Unreal Engine 5.5 installation directory."
}
Assert-Directory $ueRoot "UE_ROOT"
if (-not (Test-Path -LiteralPath $project -PathType Leaf)) {
    throw "Project file not found: $project"
}

$versionFile = Join-Path $ueRoot "Engine/Build/Build.version"
if (-not (Test-Path -LiteralPath $versionFile -PathType Leaf)) {
    throw "UE_ROOT is not an Unreal Engine installation: $ueRoot"
}
$engineVersion = Get-Content -LiteralPath $versionFile -Raw | ConvertFrom-Json
if ($engineVersion.MajorVersion -ne 5 -or $engineVersion.MinorVersion -ne 5) {
    throw "UE_ROOT must point to Unreal Engine 5.5 (found $($engineVersion.MajorVersion).$($engineVersion.MinorVersion))."
}
Write-Host "Unreal Engine 5.5 detected."

$buildTool = Join-Path $ueRoot "Engine/Build/BatchFiles/Build.bat"
$uat = Join-Path $ueRoot "Engine/Build/BatchFiles/RunUAT.bat"
foreach ($tool in @($buildTool, $uat)) {
    if (-not (Test-Path -LiteralPath $tool -PathType Leaf)) {
        throw "Required Unreal build tool not found: $tool"
    }
}
Assert-Directory $sdkRoot "ANDROID_SDK_ROOT or ANDROID_HOME"
Assert-Directory $ndkRoot "ANDROID_NDK_ROOT or NDKROOT"
Assert-Directory $javaRoot "JAVA_HOME"
if (-not (Test-Path -LiteralPath (Join-Path $javaRoot "bin/java.exe") -PathType Leaf)) {
    throw "JAVA_HOME must contain bin/java.exe."
}
if (-not (Test-Path -LiteralPath (Join-Path $sdkRoot "platforms") -PathType Container) -or
    -not (Test-Path -LiteralPath (Join-Path $sdkRoot "platform-tools") -PathType Container)) {
    throw "Android SDK must contain platforms and platform-tools: $sdkRoot"
}
if (-not (Test-Path -LiteralPath (Join-Path $ndkRoot "source.properties") -PathType Leaf) -or
    -not (Test-Path -LiteralPath (Join-Path $ndkRoot "toolchains/llvm") -PathType Container)) {
    throw "ANDROID_NDK_ROOT must contain NDK metadata and LLVM toolchains: $ndkRoot"
}
$javaExecutable = Join-Path $javaRoot "bin/java.exe"
& $javaExecutable -version *> $null
if ($LASTEXITCODE -ne 0) {
    throw "JAVA_HOME does not contain a runnable JDK."
}

$pythonCommand = Get-Command python3 -ErrorAction SilentlyContinue
if (-not $pythonCommand) {
    $pythonCommand = Get-Command python -ErrorAction SilentlyContinue
}
if (-not $pythonCommand) {
    throw "Python 3 is required to validate Android build configuration."
}
Push-Location $repositoryRoot
try {
    & $pythonCommand.Source Tools/validate_android_build.py
    if ($LASTEXITCODE -ne 0) {
        throw "Android build configuration validation failed."
    }
}
finally {
    Pop-Location
}

$env:ANDROID_HOME = $sdkRoot
$env:ANDROID_SDK_ROOT = $sdkRoot
$env:NDKROOT = $ndkRoot
$env:ANDROID_NDK_ROOT = $ndkRoot

$signingValues = @(
    $env:ANDROID_KEYSTORE,
    $env:ANDROID_KEY_ALIAS,
    $env:ANDROID_KEYSTORE_PASSWORD,
    $env:ANDROID_KEY_PASSWORD
)
if ($Configuration -eq "Shipping") {
    $signingNames = @("ANDROID_KEYSTORE", "ANDROID_KEY_ALIAS", "ANDROID_KEYSTORE_PASSWORD", "ANDROID_KEY_PASSWORD")
    for ($i = 0; $i -lt $signingNames.Count; $i++) {
        if ([string]::IsNullOrWhiteSpace($signingValues[$i])) {
            throw "Shipping requires $($signingNames[$i]) in the environment; no keystore secrets are stored in the repository."
        }
        if ($signingValues[$i].Contains("`n") -or $signingValues[$i].Contains("`r")) {
            throw "$($signingNames[$i]) must not contain line breaks."
        }
    }
    if (-not (Test-Path -LiteralPath $env:ANDROID_KEYSTORE -PathType Leaf)) {
        throw "ANDROID_KEYSTORE does not point to an existing keystore file."
    }
}

$buildRoot = Join-Path $repositoryRoot "Saved/AndroidBuild"
$logs = Join-Path $buildRoot "logs"
$output = Join-Path $buildRoot "output/$Configuration"
New-Item -ItemType Directory -Force -Path $logs, $output | Out-Null
$timestamp = (Get-Date).ToUniversalTime().ToString("yyyyMMddTHHmmssZ")
$engineIni = Join-Path $repositoryRoot "Config/DefaultEngine.ini"
$originalEngineIni = $null

function Invoke-LoggedCommand([string] $Executable, [string[]] $Arguments, [string] $LogPath) {
    $writer = [System.IO.StreamWriter]::new($LogPath, $false, [System.Text.UTF8Encoding]::new($false))
    try {
        & $Executable @Arguments 2>&1 | ForEach-Object {
            $line = "$_"
            foreach ($value in $signingValues) {
                if (-not [string]::IsNullOrEmpty($value)) {
                    $line = $line.Replace($value, "[REDACTED]")
                }
            }
            $writer.WriteLine($line)
            Write-Host $line
        }
        $exitCode = $LASTEXITCODE
    }
    finally {
        $writer.Dispose()
    }
    if ($exitCode -ne 0) {
        throw "Command failed with exit code $exitCode. See log: $LogPath"
    }
}

try {
    if ($Configuration -eq "Shipping") {
        $originalEngineIni = [System.IO.File]::ReadAllBytes($engineIni)
        $iniSigningSettings = @"

[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]
KeyStore=$($env:ANDROID_KEYSTORE)
KeyAlias=$($env:ANDROID_KEY_ALIAS)
KeyStorePassword=$($env:ANDROID_KEYSTORE_PASSWORD)
KeyPassword=$($env:ANDROID_KEY_PASSWORD)
"@
        [System.IO.File]::AppendAllText($engineIni, $iniSigningSettings, [System.Text.UTF8Encoding]::new($false))
    }

    $ubtLog = Join-Path $logs "ubt-Android-$Configuration-$timestamp.log"
    $uatLog = Join-Path $logs "uat-Android-$Configuration-$timestamp.log"
    Write-Host "Building SungaiKalimantan Android arm64 ($Configuration); output: $output"
    Invoke-LoggedCommand $buildTool @("SungaiKalimantan", "Android", $Configuration, $project, "-WaitMutex") $ubtLog

    $uatArguments = @(
        "BuildCookRun",
        "-project=$project",
        "-noP4",
        "-platform=Android",
        "-clientconfig=$Configuration",
        "-cook",
        "-skipbuild",
        "-package",
        "-stage",
        "-pak",
        "-archive",
        "-archivedirectory=$output",
        "-arch=arm64",
        "-utf8output"
    )
    if ($Configuration -eq "Shipping") {
        $uatArguments += "-distribution"
    }
    Invoke-LoggedCommand $uat $uatArguments $uatLog
    Write-Host "Android $Configuration packaging completed. Review logs in $logs and output in $output."
}
finally {
    if ($null -ne $originalEngineIni) {
        [System.IO.File]::WriteAllBytes($engineIni, $originalEngineIni)
    }
}
