# sherpa-onnx-blood

Blood bindings for the sherpa-onnx C API, as a standalone mirror-path
repository tracking the official `k2-fsa/sherpa-onnx` release tag `v2.0.4`
(see `UPSTREAM_VERSION`). Development history and commits live in the
[`blood-api` branch of `sankity/sherpa-onnx`](https://github.com/sankity/sherpa-onnx/tree/blood-api).

The layout deliberately mirrors upstream (`sherpa-onnx/blood/` at the repo
root, alongside `blood-api-examples/`), so downstream Blood projects can
link the prebuilt `v2.0.4` shared libraries without building C++ from
source, and a future upstream merge into `k2-fsa/sherpa-onnx` is a
zero-restructure drop-in once Blood stabilizes.

## Usage from another Blood package

```sh
blood pkg add github:sankity/sherpa-onnx-blood@v2.0.4 --path sherpa-onnx/blood --allow-ffi
```

For local development, reference this checkout's `sherpa-onnx/blood`
directory with a local `.Path` dependency instead. The caller needs
`allow_ffi: true` but no `ffi:` block of its own; the FFI symbols and C
sources are declared by the `sherpa_onnx` package.

## Quickstart

```sh
export SHERPA_ONNX_LIB_DIR="$(./scripts/fetch-sherpa-onnx-libs.sh)"
export LIBRARY_PATH="$SHERPA_ONNX_LIB_DIR${LIBRARY_PATH:+:$LIBRARY_PATH}"
export LD_LIBRARY_PATH="$SHERPA_ONNX_LIB_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"   # Linux
export DYLD_LIBRARY_PATH="$SHERPA_ONNX_LIB_DIR${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}" # macOS

./sherpa-onnx/blood/check.sh
./blood-api-examples/run-version.sh
./blood-api-examples/run-silero-vad.sh
```

`scripts/fetch-sherpa-onnx-libs.sh` downloads the prebuilt shared-library
tarball for `v$(cat UPSTREAM_VERSION)` for the host platform into
`.sherpa-onnx-libs/` and prints the library directory on stdout. A source
build in an upstream checkout (`build/install/lib`) is also supported as a
fallback; see `sherpa-onnx/blood/README.md`.

## Coverage

16 bound areas — 100% of the `v2.0.4` non-OHOS, non-deprecated `c-api.h`
(see `sherpa-onnx/blood/README.md` for the area-by-area table).
Post-`v2.0.4` upstream additions (`OfflineMachineTranslation`,
`OnlineSpeakerDiarization`, `FireRedVad`, and stream VAD) are intentionally
not bound here; they will be synced when the next upstream release ships
and `UPSTREAM_VERSION` is bumped.
