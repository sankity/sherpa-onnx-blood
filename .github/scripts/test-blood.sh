#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$root"

log_dir="$(mktemp -d)"

cleanup() {
    rm -rf "$log_dir"
    rm -rf \
        vosk-model-small-en-us-0.15-onnx-int8 \
        vosk-model-small-en-us-0.15-onnx-int8.zip \
        silero_vad.onnx \
        lei-jun-test.wav \
        no-silence.wav \
        vits-piper-en_US-amy-low \
        vits-piper-en_US-amy-low.tar.bz2 \
        lexicon-en-us.txt \
        generated-vits-en-lexicon-blood.wav \
        sherpa-onnx-kws-zipformer-wenetspeech-3.3M-2024-01-01-mobile \
        sherpa-onnx-kws-zipformer-wenetspeech-3.3M-2024-01-01-mobile.tar.bz2 \
        sherpa-onnx-ced-mini-audio-tagging-2024-04-19 \
        sherpa-onnx-ced-mini-audio-tagging-2024-04-19.tar.bz2 \
        sherpa-onnx-online-punct-en-2024-08-06 \
        sherpa-onnx-online-punct-en-2024-08-06.tar.bz2 \
        sherpa-onnx-whisper-tiny \
        sherpa-onnx-whisper-tiny.tar.bz2 \
        spoken-language-identification-test-wavs \
        spoken-language-identification-test-wavs.tar.bz2 \
        3dspeaker_speech_campplus_sv_zh-cn_16k-common.onnx \
        sr-data \
        sherpa-onnx-pyannote-segmentation-3-0 \
        sherpa-onnx-pyannote-segmentation-3-0.tar.bz2 \
        3dspeaker_speech_eres2net_base_sv_zh-cn_3dspeaker_16k.onnx \
        0-four-speakers-zh.wav \
        gtcrn_simple.onnx \
        inp_16k.wav \
        enhanced-offline-gtcrn-blood.wav \
        enhanced-online-gtcrn-blood.wav \
        english-mfa-v3.1.0 \
        english-mfa-v3.1.0.tar.bz2
}
trap cleanup EXIT

# Run one example, tee its output to a log, then assert the log contains
# every expected substring. Fails on a non-zero example exit (pipefail).
run_and_check() {
    local script="$1"
    shift
    local log="$log_dir/$(basename "$script").log"

    echo "::group::$script"
    bash "$script" | tee "$log"
    echo "::endgroup::"

    local needle
    for needle in "$@"; do
        if ! grep -Fq -- "$needle" "$log"; then
            echo "$script: expected output to contain: $needle" >&2
            exit 1
        fi
    done
}

run_and_check ./blood-api-examples/run-version.sh \
    sherpa-onnx \
    onnxruntime

run_and_check ./blood-api-examples/run-offline-vosk.sh \
    "ask not what your country can do for you"

run_and_check ./blood-api-examples/run-streaming-vosk.sh \
    "ask not what your country can do for you"
rm -rf vosk-model-small-en-us-0.15-onnx-int8

run_and_check ./blood-api-examples/run-silero-vad.sh
test -s ./no-silence.wav
rm -f silero_vad.onnx lei-jun-test.wav no-silence.wav

run_and_check ./blood-api-examples/run-tts-vits.sh \
    "Cancelled after"
test -s ./generated-vits-en-lexicon-blood.wav
rm -rf vits-piper-en_US-amy-low lexicon-en-us.txt generated-vits-en-lexicon-blood.wav

run_and_check ./blood-api-examples/run-keyword-spotter.sh \
    "Detected keyword"
rm -rf sherpa-onnx-kws-zipformer-wenetspeech-3.3M-2024-01-01-mobile

run_and_check ./blood-api-examples/run-audio-tagging-ced.sh \
    "prob:"
rm -rf sherpa-onnx-ced-mini-audio-tagging-2024-04-19

run_and_check ./blood-api-examples/run-online-punctuation.sh \
    "Output text:" \
    "?"
rm -rf sherpa-onnx-online-punct-en-2024-08-06

run_and_check ./blood-api-examples/run-spoken-language-id.sh \
    "Detected language: de"
rm -rf sherpa-onnx-whisper-tiny spoken-language-identification-test-wavs

run_and_check ./blood-api-examples/run-speaker-embedding.sh \
    "fangjun" \
    "leijun"
rm -rf 3dspeaker_speech_campplus_sv_zh-cn_16k-common.onnx sr-data

run_and_check ./blood-api-examples/run-offline-speaker-diarization.sh \
    "Progress:" \
    "Num speakers: 4" \
    "speaker_"
rm -rf sherpa-onnx-pyannote-segmentation-3-0 \
    3dspeaker_speech_eres2net_base_sv_zh-cn_3dspeaker_16k.onnx \
    0-four-speakers-zh.wav

run_and_check ./blood-api-examples/run-speech-denoiser-gtcrn.sh \
    "frame shift"
test -s ./enhanced-offline-gtcrn-blood.wav
test -s ./enhanced-online-gtcrn-blood.wav
rm -f gtcrn_simple.onnx inp_16k.wav enhanced-offline-gtcrn-blood.wav enhanced-online-gtcrn-blood.wav

run_and_check ./blood-api-examples/run-forced-alignment-english.sh \
    "tier: phones" \
    "tier: words"
rm -rf english-mfa-v3.1.0 english-mfa-v3.1.0.tar.bz2

echo "All real-model examples passed."
