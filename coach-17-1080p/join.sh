#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=Coach-17-Street-Level-1080p.mp4
if [ -e "$out" ]; then echo "$out already exists"; exit 1; fi
tmp=$(mktemp ./coach17.XXXXXX)
trap 'rm -f "$tmp"' EXIT
cat parts/part?? > "$tmp"
if command -v sha256sum >/dev/null; then actual=$(sha256sum "$tmp"); else actual=$(shasum -a 256 "$tmp"); fi
[ "${actual%% *}" = 033e9b7ff6b96cf8c2ec2bf141e88a5b6c85f6bbce034bff258cf0d917ed17be ] || { echo "Check that all 40 parts downloaded correctly."; exit 1; }
mv "$tmp" "$out"
echo "Verified $out"
