#!/usr/bin/env python3
"""Check Android packaging settings and build-script inputs without Unreal."""
import json
import pathlib
import re
import sys
import xml.etree.ElementTree as ET

ROOT = pathlib.Path(__file__).resolve().parent.parent
ERRORS = []


def require(condition, message):
    if not condition:
        ERRORS.append(message)


def section_values(text, section):
    values = {}
    current = None
    for line in text.splitlines():
        line = line.strip()
        if line.startswith("[") and line.endswith("]"):
            current = line[1:-1]
        elif current == section and "=" in line and not line.startswith(";"):
            key, value = line.split("=", 1)
            values[key.strip()] = value.strip()
    return values


def main():
    project = json.loads((ROOT / "SungaiKalimantan.uproject").read_text(encoding="utf-8"))
    require(project.get("EngineAssociation") == "5.4", "Keep EngineAssociation at 5.4 until an explicit version migration.")
    require(any(module.get("Name") == "SungaiKalimantan" and module.get("Type") == "Runtime"
                for module in project.get("Modules", [])), "Runtime module declaration is missing.")
    plugins = {plugin.get("Name"): plugin.get("Enabled") for plugin in project.get("Plugins", [])}
    for plugin in ("EnhancedInput", "Water", "Niagara", "PCG", "ProceduralMeshComponent"):
        require(plugins.get(plugin) is True, f"Required project plugin is not enabled: {plugin}")

    engine_text = (ROOT / "Config/DefaultEngine.ini").read_text(encoding="utf-8")
    android = section_values(engine_text, "/Script/AndroidRuntimeSettings.AndroidRuntimeSettings")
    expected = {
        "PackageName": "com.peluangku.sungaikalimantan",
        "VersionDisplayName": "0.1.0",
        "VersionCode": "1",
        "bBuildForArm64": "True",
        "bBuildForX8664": "False",
        "MinSDKVersion": "26",
        "TargetSDKVersion": "34",
        "Orientation": "Landscape",
        "bSupportsVulkan": "True",
        "bSupportsOpenGLES3": "False",
    }
    for key, value in expected.items():
        require(android.get(key) == value, f"Android setting {key} must be {value!r} (got {android.get(key)!r}).")
    require(bool(re.fullmatch(r"[a-z][a-z0-9_]*(\.[a-z][a-z0-9_]*){2,}", android.get("PackageName", ""))),
            "Android PackageName must be a lowercase Java package name.")

    game_text = (ROOT / "Config/DefaultGame.ini").read_text(encoding="utf-8")
    require('DirectoriesToAlwaysStageAsUFS=(Path="Data")' in game_text,
            "Runtime Content/Data JSON must remain staged as UFS.")
    runtime_source = (ROOT / "Source/SungaiKalimantan/System/SKRuntimeDataSubsystem.cpp").read_text(encoding="utf-8")
    data_names = re.findall(r'TEXT\("([a-z0-9_]+\.json)"\)', runtime_source)
    for name in sorted(set(data_names)):
        require((ROOT / "Content/Data" / name).is_file(), f"Runtime JSON file is missing: Content/Data/{name}")

    build_files = (
        ROOT / "Scripts/Build/BuildAndroid.sh",
        ROOT / "Scripts/Build/BuildAndroid.ps1",
    )
    for path in build_files:
        require(path.is_file() and path.stat().st_size > 0, f"Android build script is missing or empty: {path.relative_to(ROOT)}")
    shell_script = (ROOT / "Scripts/Build/BuildAndroid.sh").read_text(encoding="utf-8")
    powershell_script = (ROOT / "Scripts/Build/BuildAndroid.ps1").read_text(encoding="utf-8")
    for marker in ("Build.version", "Build.sh", "RunUAT.sh", "ANDROID_SDK_ROOT", "ANDROID_NDK_ROOT", "JAVA_HOME", "arm64", "distribution"):
        require(marker in shell_script, f"Linux build script is missing required guard/argument: {marker}")
    for marker in ("Build.version", "Build.bat", "RunUAT.bat", "ANDROID_SDK_ROOT", "ANDROID_NDK_ROOT", "JAVA_HOME", "arm64", "distribution"):
        require(marker in powershell_script, f"Windows build script is missing required guard/argument: {marker}")
    require("-package" in shell_script, "Linux BuildCookRun must request package generation.")
    require('"-package"' in powershell_script, "Windows BuildCookRun must request package generation.")
    require("ANDROID_KEYSTORE_PASSWORD" in shell_script and "ANDROID_KEY_PASSWORD" in shell_script,
            "Linux Shipping build must require keystore passwords through environment variables.")
    require("ANDROID_KEYSTORE_PASSWORD" in powershell_script and "ANDROID_KEY_PASSWORD" in powershell_script,
            "Windows Shipping build must require keystore passwords through environment variables.")

    workflow = ROOT / ".github/workflows/android-build.yml"
    workflow_text = workflow.read_text(encoding="utf-8") if workflow.is_file() else ""
    for marker in ("workflow_dispatch", "ubuntu-latest", "self-hosted", "unreal-5.5", "BuildAndroid.ps1"):
        require(marker in workflow_text, f"Android build workflow is missing: {marker}")

    for relative_path in (
        "Docs/Assets/android-icon-placeholder.svg",
        "Docs/Assets/android-splash-placeholder.svg",
    ):
        try:
            ET.parse(ROOT / relative_path)
        except (ET.ParseError, OSError) as error:
            ERRORS.append(f"Invalid procedural Android placeholder {relative_path}: {error}")

    default_map = re.search(r"^GameDefaultMap=(.+)$", engine_text, re.MULTILINE)
    map_path = ROOT / "Content" / "Maps" / "L_SungaiKalimantan.umap"
    if default_map and not map_path.is_file():
        print("WARNING: default map asset is not present; packaging/startup still requires an Unreal Editor-authored .umap.")

    print("Android build configuration: " + ("OK" if not ERRORS else "FAILED"))
    for error in ERRORS:
        print("ERROR:", error)
    return 1 if ERRORS else 0


if __name__ == "__main__":
    sys.exit(main())
