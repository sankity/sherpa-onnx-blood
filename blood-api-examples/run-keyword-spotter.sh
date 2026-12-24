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
repo=sherpa-onnx-kws-zipformer-wenetspeech-3.3M-2024-01-01-mobile
if [ ! -f ./$repo/encoder-epoch-12-avg-2-chunk-16-left-64.int8.onnx ]; then
    curl -fSL -O https://github.com/k2-fsa/sherpa-onnx/releases/download/kws-models/$repo.tar.bz2
    tar xf $repo.tar.bz2
    rm $repo.tar.bz2
fi

blood run blood_api_examples.keyword_spotter.main
