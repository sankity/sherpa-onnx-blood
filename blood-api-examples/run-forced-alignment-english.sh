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

repo=english-mfa-v3.1.0
if [ ! -f ./$repo/lexicon.txt ]; then
    curl -fSL -O https://github.com/k2-fsa/sherpa-onnx/releases/download/fa-models/$repo.tar.bz2
    tar xvf $repo.tar.bz2
    rm $repo.tar.bz2
fi

blood run blood_api_examples.forced_alignment_english.main
