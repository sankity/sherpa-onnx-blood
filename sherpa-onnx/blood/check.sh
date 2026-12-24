#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$root"

if [ -f sherpa-onnx/c-api/c-api.h ]; then
    diff -u sherpa-onnx/c-api/c-api.h sherpa-onnx/blood/csrc/c-api.h
elif [ -n "${SHERPA_ONNX_HEADER:-}" ]; then
    diff -u "$SHERPA_ONNX_HEADER" sherpa-onnx/blood/csrc/c-api.h
elif [ -f "$root/.sherpa-onnx-libs/include/sherpa-onnx/c-api/c-api.h" ]; then
    diff -u "$root/.sherpa-onnx-libs/include/sherpa-onnx/c-api/c-api.h" sherpa-onnx/blood/csrc/c-api.h
fi

blood check
blood lint

lib_dir="${SHERPA_ONNX_LIB_DIR:-}"
if [ -z "$lib_dir" ] && [ -d "$root/.sherpa-onnx-libs/lib" ]; then
    lib_dir="$root/.sherpa-onnx-libs/lib"
fi
if [ -z "$lib_dir" ] && [ -d "$root/build/install/lib" ]; then
    lib_dir="$root/build/install/lib"
fi

if [ -n "$lib_dir" ] || [ -n "${LIBRARY_PATH:-}" ]; then
    if [ -n "$lib_dir" ]; then
        export LIBRARY_PATH="$lib_dir${LIBRARY_PATH:+:$LIBRARY_PATH}"
        export LD_LIBRARY_PATH="$lib_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
        export DYLD_LIBRARY_PATH="$lib_dir${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}"
    fi
    tmp_dir="$(mktemp -d)"
    trap 'rm -rf "$tmp_dir"' EXIT
    blood test sherpa-onnx/blood
    blood build blood_api_examples.version.main -o "$tmp_dir/version"
    blood build blood_api_examples.offline_vosk.main -o "$tmp_dir/offline_vosk"
    blood build blood_api_examples.sense_voice.main -o "$tmp_dir/sense_voice"
    blood build blood_api_examples.streaming_vosk.main -o "$tmp_dir/streaming_vosk"
    blood build blood_api_examples.streaming_zipformer.main -o "$tmp_dir/streaming_zipformer"
    blood build blood_api_examples.silero_vad.main -o "$tmp_dir/silero_vad"
    blood build blood_api_examples.tts_vits.main -o "$tmp_dir/tts_vits"
    blood build blood_api_examples.keyword_spotter.main -o "$tmp_dir/keyword_spotter"
    blood build blood_api_examples.speech_denoiser_gtcrn.main -o "$tmp_dir/speech_denoiser_gtcrn"
    blood build blood_api_examples.audio_tagging_ced.main -o "$tmp_dir/audio_tagging_ced"
    blood build blood_api_examples.online_punctuation.main -o "$tmp_dir/online_punctuation"
    blood build blood_api_examples.spoken_language_id.main -o "$tmp_dir/spoken_language_id"
    blood build blood_api_examples.speaker_embedding.main -o "$tmp_dir/speaker_embedding"
    blood build blood_api_examples.offline_speaker_diarization.main -o "$tmp_dir/offline_speaker_diarization"
    blood build blood_api_examples.forced_alignment_english.main -o "$tmp_dir/forced_alignment_english"
fi
