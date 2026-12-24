#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
if [ -n "${SHERPA_ONNX_LIB_DIR:-}" ]; then
    lib_dir="$SHERPA_ONNX_LIB_DIR"
elif [ -d "$root/.sherpa-onnx-libs/lib" ]; then
    lib_dir="$root/.sherpa-onnx-libs/lib"
else
    lib_dir="$root/build/install/lib"
fi
lib_dir="$(cd "$lib_dir" && pwd)"

export LIBRARY_PATH="$lib_dir${LIBRARY_PATH:+:$LIBRARY_PATH}"
export LD_LIBRARY_PATH="$lib_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export DYLD_LIBRARY_PATH="$lib_dir${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}"

cd "$root"
repo=sherpa-onnx-online-punct-en-2024-08-06
if [ ! -d ./$repo ]; then
    curl -fSL -O https://github.com/k2-fsa/sherpa-onnx/releases/download/punctuation-models/$repo.tar.bz2
    tar xf $repo.tar.bz2
    rm $repo.tar.bz2
fi

blood run blood_api_examples.online_punctuation.main
