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
repo_root=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$(dirname "$output")"
output="$(cd "$(dirname "$output")" && pwd)/$(basename "$output")"
payload=$(mktemp -d "${TMPDIR:-/tmp}/hot4d-macos.XXXXXXXX")
trap 'rm -rf -- "$payload"' EXIT
plugin="$payload/$folder"
binary="$plugin/motion-squared-ocean.xlib"

mkdir -p "$plugin" "$payload/corresponding-source"
cp "$input_binary" "$binary"
lipo "$binary" -verify_arch "$@"
lipo -archs "$binary"
for arch in "$@"; do
  nm -arch "$arch" -gU "$binary" | awk '$NF == "_c4d_main" { found=1 } END { exit !found }'
done
codesign --force --sign - "$binary"
codesign --verify --strict "$binary"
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
