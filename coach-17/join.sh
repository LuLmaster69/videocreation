#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=Coach-17-Street-Level.mp4
if [ -e "$out" ]; then echo "$out already exists"; exit 1; fi
tmp=$(mktemp ./coach17.XXXXXX)
trap 'rm -f "$tmp"' EXIT
cat parts/part?? > "$tmp"
if command -v sha256sum >/dev/null; then actual=$(sha256sum "$tmp"); else actual=$(shasum -a 256 "$tmp"); fi
[ "${actual%% *}" = fb7978068673cc3f5e2b8a01296d864a74e889de089935793170bc4181cd5b90 ] || { echo "Check that all 29 parts downloaded correctly."; exit 1; }
mv "$tmp" "$out"
echo "Verified $out"
