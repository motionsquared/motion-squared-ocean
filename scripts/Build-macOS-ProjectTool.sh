#!/usr/bin/env bash
set -euo pipefail

fail() {
    printf '%s\n' "$*" >&2
    exit 1
}

[[ $# -ge 2 && $# -le 3 ]] || fail "Usage: $0 {R21|R23|R25|2023|2024|2025} SDK_ROOT [REPO_ROOT]"
[[ "$(uname -s)" == Darwin ]] || fail 'Run this build on macOS with Xcode installed.'

target=$1
architectures=(x86_64 arm64)
case "$target" in
    R21) abi=21014; classic_api=21000; architectures=(x86_64) ;;
    R23) abi=23004; classic_api=23000 ;;
    R25) abi=25004; classic_api=25004 ;;
    2023) abi=2022901; classic_api=2023000 ;;
    2024) abi=2023904; classic_api=2024000 ;;
    2025) abi=2025000; classic_api=2024900 ;;
    *) fail "Unsupported Maxon SDK target: $target" ;;
esac

sdk_root="$(cd "$2" && pwd -P)"
repo_root="$(cd "${3:-.}" && pwd -P)"
python="$(command -v "${HOT4D_PYTHON:-python3}")" || fail 'Python 3 is required by the Maxon source processor.'
jobs="${HOT4D_XCODE_JOBS:-2}"
[[ "$jobs" =~ ^[1-9][0-9]*$ ]] || fail 'HOT4D_XCODE_JOBS must be a positive integer.'

abi_header="$sdk_root/frameworks/core.framework/source/maxon/apibase.h"
if [[ -f "$sdk_root/frameworks/core.framework/source/maxon/apibase_version.h" ]]; then
    abi_header="$sdk_root/frameworks/core.framework/source/maxon/apibase_version.h"
fi
classic_header="$sdk_root/frameworks/cinema.framework/source/operatingsystem.h"
project_tool="$sdk_root/tools/projecttool/kernel_app.app/Contents/MacOS/kernel_app"
[[ -x "$project_tool" ]] || fail 'Extract the extended Maxon SDK on macOS, preserving executable permissions.'
if ! grep -Eq "#define[[:space:]]+MAXON_API_ABI_VERSION[[:space:]]+$abi([[:space:]]|$)" "$abi_header" ||
   ! grep -Eq "#define[[:space:]]+API_VERSION[[:space:]]+$classic_api([[:space:]]|$)" "$classic_header"; then
    fail "Expected SDK for $target with Maxon ABI $abi and Classic API $classic_api."
fi

plugin_name=motion-squared-ocean
plugin_root="$sdk_root/plugins/$plugin_name"
project_dir="$plugin_root/project"
[[ -d "$repo_root/source" && -d "$repo_root/res" &&
   -f "$repo_root/project/projectdefinition.txt" &&
   -f "$repo_root/project/framework_registration-projecttool.cpp" ]] || fail "Hot4D source tree missing at $repo_root."
[[ ! -e "$plugin_root" && ! -L "$plugin_root" ]] || fail "Use a fresh SDK extraction without a staged $plugin_name project."

mkdir -p "$project_dir"
cp -R "$repo_root/source" "$repo_root/res" "$plugin_root/"
cp "$repo_root/project/projectdefinition.txt" "$project_dir/"
cp "$repo_root/project/framework_registration-projecttool.cpp" "$plugin_root/source/framework_registration.cpp"

if [[ "$target" == R21 ]]; then
    "$python" - "$plugin_root/source/C4D_Object/OceanBranding.cpp" <<'PY'
from pathlib import Path
import sys

path = Path(sys.argv[1])
source = path.read_bytes()
include = b'#include "customgui_base.h"'
if source.count(include) != 1 or source.count(b"std::clamp(") != 3:
    raise SystemExit("Unexpected Hot4D banner source in the staged R21 project")
newline = b"\r\n" if b"\r\n" in source else b"\n"
source = source.replace(include, include + newline + b'#include "maxon/utilities/apibasemath.h"')
path.write_bytes(source.replace(b"std::clamp(", b"maxon::ClampValue("))
PY
fi

if (( abi < 2025000 )); then
    "$python" - "$plugin_root/source/OceanSimulation/OceanSimulation_decl.h" <<'PY'
from pathlib import Path
import sys

path = Path(sys.argv[1])
source = path.read_bytes()
attribute = b', MAXON_IMPLEMENTATION_MODULE("net.motionsquared.ocean")'
if source.count(attribute) != 2:
    raise SystemExit("Expected two module attributes in the staged SDK declaration")
path.write_bytes(source.replace(attribute, b""))
PY
fi

project="$project_dir/$plugin_name.xcodeproj"
project_log="$sdk_root/hot4d-projecttool.log"
generate_project() {
    (cd "$sdk_root" && "$project_tool" "g_updateproject=$sdk_root") > "$project_log" 2>&1
}

project_status=0
generate_project || project_status=$?
if (( project_status == 137 )) && [[ ! -s "$project/project.pbxproj" ]]; then
    cat "$project_log"
    project_tool_app="$sdk_root/tools/projecttool/kernel_app.app"
    codesign --display --verbose=2 "$project_tool_app" || true
    codesign --force --deep --sign - "$project_tool_app"
    project_status=0
    generate_project || project_status=$?
fi

cat "$project_log"
if (( project_status != 0 )); then
    if (( project_status != 139 )) || [[ ! -s "$project/project.pbxproj" ]] ||
       ! grep -Fq 'Project file generation finished' "$project_log"; then
        fail "Maxon Project Tool exited with status $project_status before finishing."
    fi
    printf '%s\n' 'Maxon Project Tool exited after generating the Xcode project.'
fi
[[ -s "$project/project.pbxproj" ]] || fail "Maxon Project Tool did not generate $project."

mkdir "$project_dir/.hot4d-tools"
ln -s "$python" "$project_dir/.hot4d-tools/python"
export PATH="$project_dir/.hot4d-tools:$PATH"

processor="$sdk_root/frameworks/settings/sourceprocessor/sourceprocessor.py"
frameworks=(core math)
case "$target" in
    R23|R25|2023) frameworks+=(geom) ;;
    2024|2025) frameworks+=(modeling_geom) ;;
esac
frameworks+=(mesh_misc misc cinema)
generate_sources() {
    local module=$1
    "$python" "$processor" "$module"
    [[ -s "$module/generated/hxx/register.cpp" ]] ||
        fail "Maxon Source Processor did not generate sources for $module."
}
for framework in "${frameworks[@]}"; do
    generate_sources "$sdk_root/frameworks/$framework.framework"
done
generate_sources "$plugin_root"

"$python" - "$sdk_root/frameworks/settings/compiler.xcconfig" "$sdk_root" "$repo_root" <<'PY'
from pathlib import Path
import sys

path = Path(sys.argv[1])
original = path.read_bytes()
assignment = b"OTHER_CPLUSPLUSFLAGS = $(OTHER_CPLUSPLUSFLAGS_BASE)"
if original.count(assignment) != 1:
    raise SystemExit("Expected the Maxon C++ flags assignment in compiler.xcconfig")
flags = ["-Wno-missing-template-arg-list-after-template-kw", "-fdebug-compilation-dir=."]
flags.extend(f'"-ffile-prefix-map={root}=."' for root in sys.argv[2:])
path.write_bytes(original.replace(assignment, assignment + (" " + " ".join(flags)).encode()))
PY

xcodebuild -project "$project" -target "$plugin_name" -configuration Release -sdk macosx \
    -jobs "$jobs" "ARCHS=${architectures[*]}" ONLY_ACTIVE_ARCH=NO CODE_SIGNING_ALLOWED=NO \
    LD_DYLIB_INSTALL_NAME=@rpath/motion-squared-ocean.xlib \
    COMPILER_INDEX_STORE_ENABLE=NO ENABLE_USER_SCRIPT_SANDBOXING=NO build

binary="$plugin_root/$plugin_name.xlib"
[[ -f "$binary" ]] || fail "Expected release plug-in at $binary."
actual_archs="$(xcrun lipo -archs "$binary")"
for architecture in "${architectures[@]}"; do
    [[ " $actual_archs " == *" $architecture "* ]] || fail "Missing Mach-O architecture: $architecture."
    symbols="$(xcrun nm -arch "$architecture" -gUj "$binary")"
    grep -Fxq '_c4d_main' <<< "$symbols" || fail "Missing Cinema 4D entry point on $architecture."
done
xcrun otool -L "$binary"
printf 'Built %s (%s)\n' "$binary" "$actual_archs"
