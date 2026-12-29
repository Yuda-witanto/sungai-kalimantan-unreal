#!/usr/bin/env bash
set -Eeuo pipefail

usage() {
    echo "Usage: UE_ROOT=/path/to/UE_5.5 $0 [Development|Shipping]" >&2
}

configuration="${1:-Development}"
if [[ "$configuration" != "Development" && "$configuration" != "Shipping" ]]; then
    usage
    exit 2
fi

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd -- "$script_dir/../.." && pwd)"
project="$repo_root/SungaiKalimantan.uproject"
ue_root="${UE_ROOT:-}"
sdk_root="${ANDROID_SDK_ROOT:-${ANDROID_HOME:-}}"
ndk_root="${ANDROID_NDK_ROOT:-${NDKROOT:-}}"
java_root="${JAVA_HOME:-}"

fail() {
    echo "ERROR: $*" >&2
    exit 1
}

[[ -n "$ue_root" ]] || fail "Set UE_ROOT to the Unreal Engine 5.5 installation directory."
[[ -f "$project" ]] || fail "Project file not found: $project"
[[ -f "$ue_root/Engine/Build/Build.version" ]] || fail "UE_ROOT is not an Unreal Engine installation: $ue_root"
command -v python3 >/dev/null 2>&1 || fail "Python 3 is required to validate configuration and redact signing values from build logs."

python3 - "$ue_root/Engine/Build/Build.version" <<'PY'
import json
import pathlib
import sys

version = json.loads(pathlib.Path(sys.argv[1]).read_text(encoding="utf-8"))
if (version.get("MajorVersion"), version.get("MinorVersion")) != (5, 5):
    print("ERROR: UE_ROOT must point to Unreal Engine 5.5.", file=sys.stderr)
    raise SystemExit(1)
print(f"Unreal Engine {version.get('MajorVersion')}.{version.get('MinorVersion')} detected.")
PY

build_tool="$ue_root/Engine/Build/BatchFiles/Build.sh"
uat="$ue_root/Engine/Build/BatchFiles/RunUAT.sh"
[[ -x "$build_tool" ]] || fail "UnrealBuildTool launcher not found/executable: $build_tool"
[[ -x "$uat" ]] || fail "AutomationTool launcher not found/executable: $uat"
[[ -n "$sdk_root" && -d "$sdk_root" ]] || fail "Set ANDROID_SDK_ROOT (or ANDROID_HOME) to an installed Android SDK."
[[ -n "$ndk_root" && -d "$ndk_root" ]] || fail "Set ANDROID_NDK_ROOT (or NDKROOT) to an installed Android NDK."
[[ -n "$java_root" && -x "$java_root/bin/java" ]] || fail "Set JAVA_HOME to an installed JDK with bin/java."
[[ -d "$sdk_root/platforms" && -d "$sdk_root/platform-tools" ]] || fail "Android SDK is missing platforms or platform-tools: $sdk_root"
[[ -f "$ndk_root/source.properties" && -d "$ndk_root/toolchains/llvm" ]] || fail "ANDROID_NDK_ROOT is missing NDK metadata/toolchains: $ndk_root"
"$java_root/bin/java" -version >/dev/null 2>&1 || fail "JAVA_HOME does not contain a runnable JDK."

(cd "$repo_root" && python3 Tools/validate_android_build.py)

export ANDROID_HOME="$sdk_root"
export ANDROID_SDK_ROOT="$sdk_root"
export NDKROOT="$ndk_root"
export ANDROID_NDK_ROOT="$ndk_root"

if [[ "$configuration" == "Shipping" ]]; then
    for name in ANDROID_KEYSTORE ANDROID_KEY_ALIAS ANDROID_KEYSTORE_PASSWORD ANDROID_KEY_PASSWORD; do
        [[ -n "${!name:-}" ]] || fail "Shipping requires $name in the environment; no keystore secrets are stored in the repository."
        [[ "${!name}" != *$'\n'* && "${!name}" != *$'\r'* ]] || fail "$name must not contain line breaks."
    done
    [[ -f "$ANDROID_KEYSTORE" ]] || fail "ANDROID_KEYSTORE does not point to an existing keystore file."
fi

build_root="$repo_root/Saved/AndroidBuild"
logs="$build_root/logs"
output="$build_root/output/$configuration"
mkdir -p "$logs" "$output"
timestamp="$(date -u +%Y%m%dT%H%M%SZ)"
engine_ini="$repo_root/Config/DefaultEngine.ini"
engine_ini_backup=""

restore_engine_ini() {
    if [[ -n "$engine_ini_backup" && -f "$engine_ini_backup" ]]; then
        cp -p "$engine_ini_backup" "$engine_ini"
        rm -f "$engine_ini_backup"
        engine_ini_backup=""
    fi
}
trap restore_engine_ini EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

if [[ "$configuration" == "Shipping" ]]; then
    engine_ini_backup="$(mktemp "${TMPDIR:-/tmp}/sk-engine-ini.XXXXXX")"
    cp -p "$engine_ini" "$engine_ini_backup"
    chmod 600 "$engine_ini"
    {
        printf '\n[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]\n'
        printf 'KeyStore=%s\n' "$ANDROID_KEYSTORE"
        printf 'KeyAlias=%s\n' "$ANDROID_KEY_ALIAS"
        printf 'KeyStorePassword=%s\n' "$ANDROID_KEYSTORE_PASSWORD"
        printf 'KeyPassword=%s\n' "$ANDROID_KEY_PASSWORD"
    } >> "$engine_ini"
fi

redact_output() {
    python3 -c 'import os,sys
secrets = [os.environ.get(k, "") for k in ("ANDROID_KEYSTORE", "ANDROID_KEY_ALIAS", "ANDROID_KEYSTORE_PASSWORD", "ANDROID_KEY_PASSWORD")]
secrets = sorted((s for s in secrets if s), key=len, reverse=True)
for line in sys.stdin:
    for secret in secrets:
        line = line.replace(secret, "[REDACTED]")
    sys.stdout.write(line)'
}

run_logged() {
    local log_file="$1"
    shift
    echo "Running: $1 (log: ${log_file#"$repo_root"/})"
    "$@" 2>&1 | redact_output | tee "$log_file"
}

build_log="$logs/ubt-Android-$configuration-$timestamp.log"
uat_log="$logs/uat-Android-$configuration-$timestamp.log"

echo "Building SungaiKalimantan Android arm64 ($configuration); output: ${output#"$repo_root"/}"
run_logged "$build_log" "$build_tool" SungaiKalimantan Android "$configuration" "$project" -WaitMutex

uat_args=(
    BuildCookRun
    "-project=$project"
    -noP4
    -platform=Android
    "-clientconfig=$configuration"
    -cook
    -skipbuild
    -package
    -stage
    -pak
    -archive
    "-archivedirectory=$output"
    -arch=arm64
    -utf8output
)
if [[ "$configuration" == "Shipping" ]]; then
    uat_args+=(-distribution)
fi
run_logged "$uat_log" "$uat" "${uat_args[@]}"

echo "Android $configuration packaging completed. Review logs in ${logs#"$repo_root"/} and output in ${output#"$repo_root"/}."
