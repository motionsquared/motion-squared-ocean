#!/usr/bin/env bash
set -euo pipefail

if [[ $# -lt 5 ]]; then
  printf 'Usage: %s BINARY FOLDER CINEMA_4D_VERSION OUTPUT_ZIP ARCH ...\n' "$0" >&2
  exit 2
fi

input_binary=$1
folder=$2
version=$3
output=$4
shift 4
repo_root=$(cd "$(dirname "$0")/.." && pwd -P)
if ! git -C "$repo_root" diff --quiet HEAD -- project res scripts source; then
  printf '%s\n' 'Commit the plug-in source, resources, and build scripts before packaging.' >&2
  exit 1
fi
mkdir -p "$(dirname "$output")"
output="$(cd "$(dirname "$output")" && pwd)/$(basename "$output")"
payload=$(mktemp -d "${TMPDIR:-/tmp}/hot4d-macos.XXXXXXXX")
trap 'rm -rf -- "$payload"' EXIT
plugin="$payload/$folder"
binary="$plugin/motion-squared-ocean.xlib"

mkdir -p "$plugin" "$payload/corresponding-source"
cp "$input_binary" "$binary"
read -r -a actual_archs <<< "$(lipo -archs "$binary")"
actual=$(printf '%s\n' "${actual_archs[@]}" | LC_ALL=C sort)
expected=$(printf '%s\n' "$@" | LC_ALL=C sort)
if [[ "$actual" != "$expected" ]]; then
  printf 'Expected %s, found %s\n' "$*" "${actual_archs[*]}" >&2
  exit 1
fi
install_name=@rpath/motion-squared-ocean.xlib
for arch in "$@"; do
  nm -arch "$arch" -gU "$binary" | awk '$NF == "_c4d_main" { found=1 } END { exit !found }'
  if [[ "$(otool -arch "$arch" -D "$binary" | tail -n 1)" != "$install_name" ]]; then
    printf 'Unexpected Mach-O install name for %s\n' "$arch" >&2
    exit 1
  fi
done
codesign --force --sign - "$binary"
codesign --verify --strict --all-architectures "$binary"
python3 - "$binary" "$input_binary" "$repo_root" <<'PY'
from pathlib import Path
import os
import sys

binary, original, checkout = map(Path, sys.argv[1:])
roots = [original.absolute().parent, checkout]
roots.extend(Path(os.environ[key]) for key in ("RUNNER_TEMP", "RUNNER_WORKSPACE") if os.environ.get(key))
contents = binary.read_bytes()
for root in roots:
    for path in {root.absolute(), root.resolve()}:
        marker = os.fsencode(path).rstrip(b"/")
        if marker + b"/" in contents or marker + b"\0" in contents:
            raise SystemExit(f"Build path embedded in {binary.name}")
PY
cp -R "$repo_root/res" "$plugin/res"
cp "$repo_root/LICENSE.txt" "$payload/LICENSE.txt"
git -C "$repo_root" archive HEAD -- LICENSE.txt project res scripts source docs/CHANGELOG.md \
  docs/THIRD-PARTY-NOTICES.md docs/legacy/README.txt |
  tar -xf - -C "$payload/corresponding-source"
cat > "$payload/INSTALL.txt" <<EOF
Hot4D 2026 Legacy by M2
macOS build preview for Cinema 4D $version
Supported processor architectures: $*

Quit Cinema 4D and copy the entire $folder folder into its user plugins
folder. Keep the .xlib file and res folder together.

This plug-in is ad hoc signed. Developer ID signing, notarization, and in-app
validation are pending. New objects use temporary plug-in IDs. Use copies
of working scenes for testing.
EOF
ditto -c -k "$payload" "$output"
unzip -t "$output"
shasum -a 256 "$output"
