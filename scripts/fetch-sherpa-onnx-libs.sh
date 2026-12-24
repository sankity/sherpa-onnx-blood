#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
ver="${SHERPA_ONNX_VERSION:-$(tr -d '[:space:]' < "$root/UPSTREAM_VERSION")}"

platform="$(uname -sm)"
case "$platform" in
    "Linux x86_64") stem="sherpa-onnx-v${ver}-linux-x64-shared-lib" ;;
    "Linux aarch64") stem="sherpa-onnx-v${ver}-linux-aarch64-shared-cpu-lib" ;;
    "Darwin arm64") stem="sherpa-onnx-v${ver}-osx-arm64-shared-lib" ;;
    "Darwin x86_64") stem="sherpa-onnx-v${ver}-osx-x64-shared-lib" ;;
    *) echo "fetch-sherpa-onnx-libs: unsupported platform: $platform" >&2; exit 1 ;;
esac

cache_dir="${SHERPA_ONNX_CACHE_DIR:-$root/.sherpa-onnx-libs}"
archive="$stem.tar.bz2"

if [ ! -d "$cache_dir/$stem/lib" ] || ! ls "$cache_dir/$stem/lib"/libsherpa-onnx-c-api.* >/dev/null 2>&1; then
    mkdir -p "$cache_dir"
    tmp="$(mktemp "$cache_dir/.download.XXXXXX")"
    trap 'rm -f "$tmp"' EXIT
    echo "fetch-sherpa-onnx-libs: downloading $archive" >&2
    curl -fSL "https://github.com/k2-fsa/sherpa-onnx/releases/download/v${ver}/$archive" -o "$tmp"
    echo "fetch-sherpa-onnx-libs: extracting $archive" >&2
    mkdir -p "$cache_dir/$stem"
    tar -xjf "$tmp" -C "$cache_dir/$stem" --strip-components=1
    rm -f "$tmp"
    trap - EXIT
else
    echo "fetch-sherpa-onnx-libs: using cached $stem" >&2
fi

ln -sfn "$stem/lib" "$cache_dir/lib"
if [ -d "$cache_dir/$stem/include" ]; then
    ln -sfn "$stem/include" "$cache_dir/include"
fi

printf '%s\n' "$cache_dir/lib"
