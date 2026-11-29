#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 2 ]]; then
  printf 'Usage: %s SDK_ROOT BUILD_DIRECTORY\n' "$0" >&2
  exit 2
fi

repo_root=$(cd "$(dirname "$0")/.." && pwd)
sdk_root=$(cd "$1" && pwd)
mkdir -p "$2"
build_dir=$(cd "$2" && pwd)

if [[ $(uname -s) != Darwin ]]; then
  printf 'A macOS host with Xcode is required.\n' >&2
  exit 2
fi
if ! grep -q 'MAXON_API_ABI_VERSION 2026000' "$sdk_root/frameworks/core.framework/source/maxon/apibase_version.h"; then
  printf 'Use the Cinema 4D 2026.0.0 extended SDK.\n' >&2
  exit 2
fi

custom_paths="$build_dir/custom_paths.txt"
printf 'MODULE %s\n' "$repo_root" > "$custom_paths"
cmake --preset macos_universal_xcode -S "$sdk_root" -B "$build_dir" \
  "-DMAXON_SDK_CUSTOM_PATHS_FILE=$custom_paths" \
  "-DPython3_EXECUTABLE=$(command -v python3)" \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0
cmake --build "$build_dir" --config Release --target motion-squared-ocean --parallel 2 -- \
  ONLY_ACTIVE_ARCH=NO CODE_SIGNING_ALLOWED=NO
