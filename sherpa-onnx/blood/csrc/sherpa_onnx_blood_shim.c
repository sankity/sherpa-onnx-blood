#if defined(_WIN32) && !defined(SHERPA_ONNX_BUILD_SHARED_LIBS)
#define SHERPA_ONNX_BUILD_SHARED_LIBS 1
#endif
#include "c-api.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(int32_t) == 4, "sherpa-onnx requires a 4-byte int32_t");
_Static_assert(sizeof(float) == 4, "sherpa-onnx requires a 4-byte float");
#if UINTPTR_MAX == UINT64_MAX
_Static_assert(sizeof(void *) == 8, "sherpa-onnx requires 64-bit pointers");
#endif

typedef struct RawWaveMeta {
    int32_t sample_rate;
    int32_t num_samples;
} RawWaveMeta;

typedef struct RawMultiWaveMeta {
    int32_t sample_rate;
    int32_t num_channels;
    int32_t num_samples;
} RawMultiWaveMeta;

typedef struct RawSpeechSegmentMeta {
    int64_t start;
    int32_t n;
} RawSpeechSegmentMeta;

typedef struct RawGenerationMeta {
    float silence_scale;
    float speed;
    int32_t sid;
    int32_t reference_sample_rate;
    int32_t num_steps;
} RawGenerationMeta;

typedef struct RawOfflineDiarizationMeta {
    int32_t num_speakers;
    int32_t num_segments;
} RawOfflineDiarizationMeta;

typedef struct RawSourceSeparationMeta {
    int32_t num_stems;
    int32_t sample_rate;
} RawSourceSeparationMeta;

_Static_assert(sizeof(RawWaveMeta) == 8, "RawWaveMeta must match Blood layout");
_Static_assert(offsetof(RawWaveMeta, sample_rate) == 0, "RawWaveMeta.sample_rate offset");
_Static_assert(offsetof(RawWaveMeta, num_samples) == 4, "RawWaveMeta.num_samples offset");
_Static_assert(sizeof(RawMultiWaveMeta) == 12, "RawMultiWaveMeta must match Blood layout");
_Static_assert(offsetof(RawMultiWaveMeta, sample_rate) == 0, "RawMultiWaveMeta.sample_rate offset");
_Static_assert(offsetof(RawMultiWaveMeta, num_channels) == 4, "RawMultiWaveMeta.num_channels offset");
_Static_assert(offsetof(RawMultiWaveMeta, num_samples) == 8, "RawMultiWaveMeta.num_samples offset");
_Static_assert(sizeof(RawSpeechSegmentMeta) == 16, "RawSpeechSegmentMeta must match Blood layout");
_Static_assert(offsetof(RawSpeechSegmentMeta, start) == 0, "RawSpeechSegmentMeta.start offset");
_Static_assert(offsetof(RawSpeechSegmentMeta, n) == 8, "RawSpeechSegmentMeta.n offset");
_Static_assert(sizeof(RawGenerationMeta) == 20, "RawGenerationMeta must match Blood layout");
_Static_assert(offsetof(RawGenerationMeta, silence_scale) == 0, "RawGenerationMeta.silence_scale offset");
_Static_assert(offsetof(RawGenerationMeta, speed) == 4, "RawGenerationMeta.speed offset");
_Static_assert(offsetof(RawGenerationMeta, sid) == 8, "RawGenerationMeta.sid offset");
_Static_assert(offsetof(RawGenerationMeta, reference_sample_rate) == 12, "RawGenerationMeta.reference_sample_rate offset");
_Static_assert(offsetof(RawGenerationMeta, num_steps) == 16, "RawGenerationMeta.num_steps offset");
_Static_assert(sizeof(RawOfflineDiarizationMeta) == 8, "RawOfflineDiarizationMeta must match Blood layout");
_Static_assert(offsetof(RawOfflineDiarizationMeta, num_speakers) == 0, "RawOfflineDiarizationMeta.num_speakers offset");
_Static_assert(offsetof(RawOfflineDiarizationMeta, num_segments) == 4, "RawOfflineDiarizationMeta.num_segments offset");
_Static_assert(sizeof(RawSourceSeparationMeta) == 8, "RawSourceSeparationMeta must match Blood layout");
_Static_assert(offsetof(RawSourceSeparationMeta, num_stems) == 0, "RawSourceSeparationMeta.num_stems offset");
_Static_assert(offsetof(RawSourceSeparationMeta, sample_rate) == 4, "RawSourceSeparationMeta.sample_rate offset");
_Static_assert(sizeof(SherpaOnnxOfflineSpeakerDiarizationSegment) == 16, "OfflineSpeakerDiarizationSegment must match Blood layout");
_Static_assert(offsetof(SherpaOnnxOfflineSpeakerDiarizationSegment, start) == 0, "OfflineSpeakerDiarizationSegment.start offset");
_Static_assert(offsetof(SherpaOnnxOfflineSpeakerDiarizationSegment, end) == 4, "OfflineSpeakerDiarizationSegment.end offset");
_Static_assert(offsetof(SherpaOnnxOfflineSpeakerDiarizationSegment, speaker) == 8, "OfflineSpeakerDiarizationSegment.speaker offset");
_Static_assert(offsetof(SherpaOnnxOfflineSpeakerDiarizationSegment, confidence) == 12, "OfflineSpeakerDiarizationSegment.confidence offset");

int32_t sherpa_onnx_blood_abi_check(void) {
    return 1;
}

const SherpaOnnxWave *sherpa_onnx_blood_wave_read(
    const char *filename, RawWaveMeta *out_meta) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_samples = 0;
    }
    if (!filename || !out_meta) {
        return NULL;
    }
    const SherpaOnnxWave *w = SherpaOnnxReadWave(filename);
    if (!w) {
        return NULL;
    }
    if (w->num_samples < 0 || (w->num_samples > 0 && !w->samples)) {
        SherpaOnnxFreeWave(w);
        return NULL;
    }
    out_meta->sample_rate = w->sample_rate;
    out_meta->num_samples = w->num_samples;
    return w;
}

const SherpaOnnxWave *sherpa_onnx_blood_wave_read_bytes(
    const uint8_t *data, size_t len, RawWaveMeta *out_meta) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_samples = 0;
    }
    if (!out_meta || len > (size_t)INT32_MAX || (len > 0 && !data)) {
        return NULL;
    }
    if (len == 0) {
        return NULL;
    }
    const SherpaOnnxWave *w = SherpaOnnxReadWaveFromBinaryData(
        (const char *)data, (int32_t)len);
    if (!w) {
        return NULL;
    }
    if (w->num_samples < 0 || (w->num_samples > 0 && !w->samples)) {
        SherpaOnnxFreeWave(w);
        return NULL;
    }
    out_meta->sample_rate = w->sample_rate;
    out_meta->num_samples = w->num_samples;
    return w;
}

int32_t sherpa_onnx_blood_wave_copy_and_free(
    const SherpaOnnxWave *w, float *dst, size_t dst_len) {
    int32_t ok = 0;
    if (w) {
        int32_t n = w->num_samples;
        if (n == 0) {
            ok = 1;
        } else if (n > 0 && w->samples && dst &&
                   (size_t)n <= dst_len &&
                   (size_t)n <= SIZE_MAX / sizeof(float)) {
            memcpy(dst, w->samples, (size_t)n * sizeof(float));
            ok = 1;
        }
    }
    SherpaOnnxFreeWave(w);
    return ok;
}

const SherpaOnnxMultiChannelWave *sherpa_onnx_blood_wave_read_multi(
    const char *filename, RawMultiWaveMeta *out_meta) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_channels = 0;
        out_meta->num_samples = 0;
    }
    if (!filename || !out_meta) {
        return NULL;
    }
    const SherpaOnnxMultiChannelWave *w = SherpaOnnxReadWaveMultiChannel(filename);
    if (!w) {
        return NULL;
    }
    int32_t nc = w->num_channels;
    int32_t ns = w->num_samples;
    if (nc <= 0 || ns < 0 || (nc > 0 && ns > 0 && !w->samples)) {
        SherpaOnnxFreeMultiChannelWave(w);
        return NULL;
    }
    out_meta->sample_rate = w->sample_rate;
    out_meta->num_channels = nc;
    out_meta->num_samples = ns;
    return w;
}

int32_t sherpa_onnx_blood_wave_copy_multi_and_free(
    const SherpaOnnxMultiChannelWave *w, float *dst, size_t dst_len) {
    int32_t ok = 0;
    if (w) {
        int32_t nc = w->num_channels;
        int32_t ns = w->num_samples;
        if (nc >= 0 && ns >= 0) {
            if (nc == 0 || ns == 0) {
                ok = 1;
            } else if (w->samples && dst &&
                       (size_t)nc <= SIZE_MAX / (size_t)ns &&
                       (size_t)nc * (size_t)ns <= SIZE_MAX / sizeof(float)) {
                size_t u_nc = (size_t)nc;
                size_t u_ns = (size_t)ns;
                size_t total = u_nc * u_ns;
                if (total <= dst_len) {
                    int32_t all = 1;
                    for (int32_t c = 0; c < nc; ++c) {
                        if (!w->samples[c]) {
                            all = 0;
                            break;
                        }
                    }
                    if (all) {
                        for (int32_t c = 0; c < nc; ++c) {
                            memcpy(dst + (size_t)c * u_ns, w->samples[c],
                                   u_ns * sizeof(float));
                        }
                        ok = 1;
                    }
                }
            }
        }
    }
    SherpaOnnxFreeMultiChannelWave(w);
    return ok;
}

int32_t sherpa_onnx_blood_wave_write_multi(
    const float *flat, size_t flat_len, int32_t num_channels,
    int32_t num_samples, int32_t sample_rate, const char *filename) {
    if (!filename || num_channels <= 0 || num_samples < 0 || sample_rate <= 0) {
        return 0;
    }
    size_t u_nc = (size_t)num_channels;
    size_t u_ns = (size_t)num_samples;
    if (u_ns != 0 && u_nc > SIZE_MAX / u_ns) {
        return 0;
    }
    size_t total = u_nc * u_ns;
    if (total > SIZE_MAX / sizeof(float)) {
        return 0;
    }
    if (flat_len != total) {
        return 0;
    }
    if (total > 0 && !flat) {
        return 0;
    }
    if (u_nc > SIZE_MAX / sizeof(const float *)) {
        return 0;
    }
    const float **ptrs = (const float **)malloc(u_nc * sizeof(const float *));
    if (!ptrs) {
        return 0;
    }
    for (size_t c = 0; c < u_nc; ++c) {
        ptrs[c] = u_ns == 0 ? NULL : flat + c * u_ns;
    }
    int32_t rc = SherpaOnnxWriteWaveMultiChannel(
        ptrs, num_samples, sample_rate, num_channels, filename);
    free(ptrs);
    return rc;
}

const SherpaOnnxResampleOut *sherpa_onnx_blood_resample_run(
    const SherpaOnnxLinearResampler *p, const float *input, size_t input_len,
    int32_t flush, int32_t *out_n) {
    if (out_n) {
        *out_n = 0;
    }
    if (!p || !out_n || input_len > (size_t)INT32_MAX) {
        return NULL;
    }
    if (input_len > 0 && !input) {
        return NULL;
    }
    float dummy = 0.0f;
    const float *in = input_len == 0 ? &dummy : input;
    const SherpaOnnxResampleOut *out = SherpaOnnxLinearResamplerResample(
        p, in, (int32_t)input_len, flush);
    if (!out) {
        return NULL;
    }
    if (out->n < 0 || (out->n > 0 && !out->samples)) {
        SherpaOnnxLinearResamplerResampleFree(out);
        return NULL;
    }
    *out_n = out->n;
    return out;
}

int32_t sherpa_onnx_blood_resample_copy_and_free(
    const SherpaOnnxResampleOut *out, float *dst, size_t dst_len) {
    int32_t ok = 0;
    if (out) {
        int32_t n = out->n;
        if (n == 0) {
            ok = 1;
        } else if (n > 0 && out->samples && dst &&
                   (size_t)n <= dst_len &&
                   (size_t)n <= SIZE_MAX / sizeof(float)) {
            memcpy(dst, out->samples, (size_t)n * sizeof(float));
            ok = 1;
        }
    }
    SherpaOnnxLinearResamplerResampleFree(out);
    return ok;
}

int32_t sherpa_onnx_blood_cbuf_get(
    const SherpaOnnxCircularBuffer *buf, int64_t start_index, int32_t n,
    float *dst, size_t dst_len) {
    if (!buf || n < 0 || (size_t)n > dst_len) {
        return 0;
    }
    if (n == 0) {
        return 1;
    }
    if (!dst || (size_t)n > SIZE_MAX / sizeof(float)) {
        return 0;
    }
    const float *got = SherpaOnnxCircularBufferGet(buf, start_index, n);
    if (!got) {
        return 0;
    }
    memcpy(dst, got, (size_t)n * sizeof(float));
    SherpaOnnxCircularBufferFree(got);
    return 1;
}

static const char *non_empty_or_null(const char *s) {
    return (s && s[0] != '\0') ? s : NULL;
}

static void normalize_offline_config(SherpaOnnxOfflineRecognizerConfig *cfg) {
    cfg->model_config.transducer.encoder =
        non_empty_or_null(cfg->model_config.transducer.encoder);
    cfg->model_config.transducer.decoder =
        non_empty_or_null(cfg->model_config.transducer.decoder);
    cfg->model_config.transducer.joiner =
        non_empty_or_null(cfg->model_config.transducer.joiner);
    cfg->model_config.paraformer.model =
        non_empty_or_null(cfg->model_config.paraformer.model);
    cfg->model_config.nemo_ctc.model =
        non_empty_or_null(cfg->model_config.nemo_ctc.model);
    cfg->model_config.whisper.encoder =
        non_empty_or_null(cfg->model_config.whisper.encoder);
    cfg->model_config.whisper.decoder =
        non_empty_or_null(cfg->model_config.whisper.decoder);
    cfg->model_config.whisper.language =
        non_empty_or_null(cfg->model_config.whisper.language);
    cfg->model_config.whisper.task =
        non_empty_or_null(cfg->model_config.whisper.task);
    cfg->model_config.tdnn.model =
        non_empty_or_null(cfg->model_config.tdnn.model);
    cfg->model_config.tokens =
        non_empty_or_null(cfg->model_config.tokens);
    cfg->model_config.provider =
        non_empty_or_null(cfg->model_config.provider);
    cfg->model_config.model_type =
        non_empty_or_null(cfg->model_config.model_type);
    cfg->model_config.modeling_unit =
        non_empty_or_null(cfg->model_config.modeling_unit);
    cfg->model_config.bpe_vocab =
        non_empty_or_null(cfg->model_config.bpe_vocab);
    cfg->model_config.telespeech_ctc =
        non_empty_or_null(cfg->model_config.telespeech_ctc);
    cfg->model_config.sense_voice.model =
        non_empty_or_null(cfg->model_config.sense_voice.model);
    cfg->model_config.sense_voice.language =
        non_empty_or_null(cfg->model_config.sense_voice.language);
    cfg->model_config.moonshine.preprocessor =
        non_empty_or_null(cfg->model_config.moonshine.preprocessor);
    cfg->model_config.moonshine.encoder =
        non_empty_or_null(cfg->model_config.moonshine.encoder);
    cfg->model_config.moonshine.uncached_decoder =
        non_empty_or_null(cfg->model_config.moonshine.uncached_decoder);
    cfg->model_config.moonshine.cached_decoder =
        non_empty_or_null(cfg->model_config.moonshine.cached_decoder);
    cfg->model_config.moonshine.merged_decoder =
        non_empty_or_null(cfg->model_config.moonshine.merged_decoder);
    cfg->model_config.fire_red_asr.encoder =
        non_empty_or_null(cfg->model_config.fire_red_asr.encoder);
    cfg->model_config.fire_red_asr.decoder =
        non_empty_or_null(cfg->model_config.fire_red_asr.decoder);
    cfg->model_config.dolphin.model =
        non_empty_or_null(cfg->model_config.dolphin.model);
    cfg->model_config.zipformer_ctc.model =
        non_empty_or_null(cfg->model_config.zipformer_ctc.model);
    cfg->model_config.canary.encoder =
        non_empty_or_null(cfg->model_config.canary.encoder);
    cfg->model_config.canary.decoder =
        non_empty_or_null(cfg->model_config.canary.decoder);
    cfg->model_config.canary.src_lang =
        non_empty_or_null(cfg->model_config.canary.src_lang);
    cfg->model_config.canary.tgt_lang =
        non_empty_or_null(cfg->model_config.canary.tgt_lang);
    cfg->model_config.wenet_ctc.model =
        non_empty_or_null(cfg->model_config.wenet_ctc.model);
    cfg->model_config.omnilingual.model =
        non_empty_or_null(cfg->model_config.omnilingual.model);
    cfg->model_config.medasr.model =
        non_empty_or_null(cfg->model_config.medasr.model);
    cfg->model_config.funasr_nano.encoder_adaptor =
        non_empty_or_null(cfg->model_config.funasr_nano.encoder_adaptor);
    cfg->model_config.funasr_nano.llm =
        non_empty_or_null(cfg->model_config.funasr_nano.llm);
    cfg->model_config.funasr_nano.embedding =
        non_empty_or_null(cfg->model_config.funasr_nano.embedding);
    cfg->model_config.funasr_nano.tokenizer =
        non_empty_or_null(cfg->model_config.funasr_nano.tokenizer);
    cfg->model_config.funasr_nano.system_prompt =
        non_empty_or_null(cfg->model_config.funasr_nano.system_prompt);
    cfg->model_config.funasr_nano.user_prompt =
        non_empty_or_null(cfg->model_config.funasr_nano.user_prompt);
    cfg->model_config.funasr_nano.language =
        non_empty_or_null(cfg->model_config.funasr_nano.language);
    cfg->model_config.funasr_nano.hotwords =
        non_empty_or_null(cfg->model_config.funasr_nano.hotwords);
    cfg->model_config.fire_red_asr_ctc.model =
        non_empty_or_null(cfg->model_config.fire_red_asr_ctc.model);
    cfg->model_config.qwen3_asr.conv_frontend =
        non_empty_or_null(cfg->model_config.qwen3_asr.conv_frontend);
    cfg->model_config.qwen3_asr.encoder =
        non_empty_or_null(cfg->model_config.qwen3_asr.encoder);
    cfg->model_config.qwen3_asr.decoder =
        non_empty_or_null(cfg->model_config.qwen3_asr.decoder);
    cfg->model_config.qwen3_asr.tokenizer =
        non_empty_or_null(cfg->model_config.qwen3_asr.tokenizer);
    cfg->model_config.qwen3_asr.hotwords =
        non_empty_or_null(cfg->model_config.qwen3_asr.hotwords);
    cfg->model_config.cohere_transcribe.encoder =
        non_empty_or_null(cfg->model_config.cohere_transcribe.encoder);
    cfg->model_config.cohere_transcribe.decoder =
        non_empty_or_null(cfg->model_config.cohere_transcribe.decoder);
    cfg->model_config.cohere_transcribe.language =
        non_empty_or_null(cfg->model_config.cohere_transcribe.language);
    cfg->model_config.w2v_bert_ctc.model =
        non_empty_or_null(cfg->model_config.w2v_bert_ctc.model);
    cfg->model_config.kaldi.model_dir =
        non_empty_or_null(cfg->model_config.kaldi.model_dir);
    cfg->lm_config.model =
        non_empty_or_null(cfg->lm_config.model);
    cfg->decoding_method =
        non_empty_or_null(cfg->decoding_method);
    cfg->hotwords_file =
        non_empty_or_null(cfg->hotwords_file);
    cfg->rule_fsts =
        non_empty_or_null(cfg->rule_fsts);
    cfg->rule_fars =
        non_empty_or_null(cfg->rule_fars);
    cfg->hr.dict_dir =
        non_empty_or_null(cfg->hr.dict_dir);
    cfg->hr.lexicon =
        non_empty_or_null(cfg->hr.lexicon);
    cfg->hr.rule_fsts =
        non_empty_or_null(cfg->hr.rule_fsts);
    cfg->ctc_fst_decoder_config.graph =
        non_empty_or_null(cfg->ctc_fst_decoder_config.graph);
}

static void normalize_online_model_config(SherpaOnnxOnlineModelConfig *m) {
    m->transducer.encoder = non_empty_or_null(m->transducer.encoder);
    m->transducer.decoder = non_empty_or_null(m->transducer.decoder);
    m->transducer.joiner = non_empty_or_null(m->transducer.joiner);
    m->paraformer.encoder = non_empty_or_null(m->paraformer.encoder);
    m->paraformer.decoder = non_empty_or_null(m->paraformer.decoder);
    m->zipformer2_ctc.model = non_empty_or_null(m->zipformer2_ctc.model);
    m->tokens = non_empty_or_null(m->tokens);
    m->provider = non_empty_or_null(m->provider);
    m->model_type = non_empty_or_null(m->model_type);
    m->modeling_unit = non_empty_or_null(m->modeling_unit);
    m->bpe_vocab = non_empty_or_null(m->bpe_vocab);
    m->tokens_buf =
        m->tokens_buf_size > 0 ? non_empty_or_null(m->tokens_buf) : NULL;
    m->nemo_ctc.model = non_empty_or_null(m->nemo_ctc.model);
    m->t_one_ctc.model = non_empty_or_null(m->t_one_ctc.model);
    m->kaldi.model_dir = non_empty_or_null(m->kaldi.model_dir);
}

static void normalize_online_config(SherpaOnnxOnlineRecognizerConfig *cfg) {
    normalize_online_model_config(&cfg->model_config);
    cfg->decoding_method =
        non_empty_or_null(cfg->decoding_method);
    cfg->hotwords_file =
        non_empty_or_null(cfg->hotwords_file);
    cfg->ctc_fst_decoder_config.graph =
        non_empty_or_null(cfg->ctc_fst_decoder_config.graph);
    cfg->rule_fsts =
        non_empty_or_null(cfg->rule_fsts);
    cfg->rule_fars =
        non_empty_or_null(cfg->rule_fars);
    cfg->hotwords_buf =
        cfg->hotwords_buf_size > 0
            ? non_empty_or_null(cfg->hotwords_buf)
            : NULL;
    cfg->hr.dict_dir =
        non_empty_or_null(cfg->hr.dict_dir);
    cfg->hr.lexicon =
        non_empty_or_null(cfg->hr.lexicon);
    cfg->hr.rule_fsts =
        non_empty_or_null(cfg->hr.rule_fsts);
}

const SherpaOnnxOnlineRecognizer *
sherpa_onnx_blood_create_online_recognizer(
    const SherpaOnnxOnlineRecognizerConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOnlineRecognizerConfig cfg = *in;
    normalize_online_config(&cfg);
    return SherpaOnnxCreateOnlineRecognizer(&cfg);
}

int32_t sherpa_onnx_blood_decode_multiple_online_streams(
    const SherpaOnnxOnlineRecognizer *rec,
    const uint64_t *handles,
    size_t n) {
    if (!rec) {
        return 0;
    }
    if (n > (size_t)INT32_MAX) {
        return 0;
    }
    if (n == 0) {
        return 1;
    }
    if (!handles) {
        return 0;
    }
    const SherpaOnnxOnlineStream *stack_ptrs[64];
    const SherpaOnnxOnlineStream **ptrs = stack_ptrs;
    if (n > 64) {
        if (n > SIZE_MAX / sizeof(*ptrs)) {
            return 0;
        }
        ptrs = (const SherpaOnnxOnlineStream **)malloc(n * sizeof(*ptrs));
        if (!ptrs) {
            return 0;
        }
    }
    int32_t ok = 1;
    for (size_t i = 0; i < n; ++i) {
        if (handles[i] == 0) {
            ok = 0;
            break;
        }
        ptrs[i] = (const SherpaOnnxOnlineStream *)(uintptr_t)handles[i];
    }
    if (ok) {
        SherpaOnnxDecodeMultipleOnlineStreams(rec, ptrs, (int32_t)n);
    }
    if (ptrs != stack_ptrs) {
        free(ptrs);
    }
    return ok;
}

uint64_t sherpa_onnx_blood_online_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOnlineRecognizerConfig);
}

uint64_t sherpa_onnx_blood_online_model_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOnlineModelConfig);
}

const SherpaOnnxKeywordSpotter *sherpa_onnx_blood_create_keyword_spotter(
    const SherpaOnnxKeywordSpotterConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxKeywordSpotterConfig cfg = *in;
    normalize_online_model_config(&cfg.model_config);
    cfg.keywords_file = non_empty_or_null(cfg.keywords_file);
    if (cfg.keywords_buf_size <= 0 || !cfg.keywords_buf) {
        cfg.keywords_buf = NULL;
        cfg.keywords_buf_size = 0;
    }
    return SherpaOnnxCreateKeywordSpotter(&cfg);
}

int32_t sherpa_onnx_blood_decode_multiple_keyword_streams(
    const SherpaOnnxKeywordSpotter *kws,
    const uint64_t *handles,
    size_t n) {
    if (!kws) {
        return 0;
    }
    if (n > (size_t)INT32_MAX) {
        return 0;
    }
    if (n == 0) {
        return 1;
    }
    if (!handles) {
        return 0;
    }
    const SherpaOnnxOnlineStream *stack_ptrs[64];
    const SherpaOnnxOnlineStream **ptrs = stack_ptrs;
    if (n > 64) {
        if (n > SIZE_MAX / sizeof(*ptrs)) {
            return 0;
        }
        ptrs = (const SherpaOnnxOnlineStream **)malloc(n * sizeof(*ptrs));
        if (!ptrs) {
            return 0;
        }
    }
    int32_t ok = 1;
    for (size_t i = 0; i < n; ++i) {
        if (handles[i] == 0) {
            ok = 0;
            break;
        }
        ptrs[i] = (const SherpaOnnxOnlineStream *)(uintptr_t)handles[i];
    }
    if (ok) {
        SherpaOnnxDecodeMultipleKeywordStreams(kws, ptrs, (int32_t)n);
    }
    if (ptrs != stack_ptrs) {
        free(ptrs);
    }
    return ok;
}

uint64_t sherpa_onnx_blood_kws_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxKeywordSpotterConfig);
}

const SherpaOnnxOfflineRecognizer *
sherpa_onnx_blood_create_offline_recognizer(
    const SherpaOnnxOfflineRecognizerConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOfflineRecognizerConfig cfg = *in;
    normalize_offline_config(&cfg);
    return SherpaOnnxCreateOfflineRecognizer(&cfg);
}

void sherpa_onnx_blood_offline_recognizer_set_config(
    const SherpaOnnxOfflineRecognizer *rec,
    const SherpaOnnxOfflineRecognizerConfig *in) {
    if (!rec || !in) {
        return;
    }
    SherpaOnnxOfflineRecognizerConfig cfg = *in;
    normalize_offline_config(&cfg);
    SherpaOnnxOfflineRecognizerSetConfig(rec, &cfg);
}

int32_t sherpa_onnx_blood_decode_multiple_offline_streams(
    const SherpaOnnxOfflineRecognizer *rec,
    const uint64_t *handles,
    size_t n) {
    if (!rec) {
        return 0;
    }
    if (n > (size_t)INT32_MAX) {
        return 0;
    }
    if (n == 0) {
        return 1;
    }
    if (!handles) {
        return 0;
    }
    const SherpaOnnxOfflineStream *stack_ptrs[64];
    const SherpaOnnxOfflineStream **ptrs = stack_ptrs;
    if (n > 64) {
        if (n > SIZE_MAX / sizeof(*ptrs)) {
            return 0;
        }
        ptrs = (const SherpaOnnxOfflineStream **)malloc(n * sizeof(*ptrs));
        if (!ptrs) {
            return 0;
        }
    }
    int32_t ok = 1;
    for (size_t i = 0; i < n; ++i) {
        if (handles[i] == 0) {
            ok = 0;
            break;
        }
        ptrs[i] = (const SherpaOnnxOfflineStream *)(uintptr_t)handles[i];
    }
    if (ok) {
        SherpaOnnxDecodeMultipleOfflineStreams(rec, ptrs, (int32_t)n);
    }
    if (ptrs != stack_ptrs) {
        free(ptrs);
    }
    return ok;
}

uint64_t sherpa_onnx_blood_offline_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineRecognizerConfig);
}

uint64_t sherpa_onnx_blood_offline_model_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineModelConfig);
}

const SherpaOnnxVoiceActivityDetector *sherpa_onnx_blood_create_vad(
    const SherpaOnnxVadModelConfig *in, float buffer_size_in_seconds) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxVadModelConfig cfg = *in;
    cfg.silero_vad.model = non_empty_or_null(cfg.silero_vad.model);
    cfg.provider = non_empty_or_null(cfg.provider);
    cfg.ten_vad.model = non_empty_or_null(cfg.ten_vad.model);
    return SherpaOnnxCreateVoiceActivityDetector(&cfg, buffer_size_in_seconds);
}

uint64_t sherpa_onnx_blood_vad_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxVadModelConfig);
}

const SherpaOnnxSpeechSegment *sherpa_onnx_blood_vad_front(
    const SherpaOnnxVoiceActivityDetector *p, RawSpeechSegmentMeta *out_meta) {
    if (out_meta) {
        out_meta->start = 0;
        out_meta->n = 0;
    }
    if (!p || !out_meta) {
        return NULL;
    }
    if (SherpaOnnxVoiceActivityDetectorEmpty(p)) {
        return NULL;
    }
    const SherpaOnnxSpeechSegment *seg = SherpaOnnxVoiceActivityDetectorFront(p);
    if (!seg) {
        return NULL;
    }
    out_meta->start = seg->start;
    out_meta->n = seg->n;
    return seg;
}

int32_t sherpa_onnx_blood_speech_segment_copy_and_free(
    const SherpaOnnxSpeechSegment *seg, float *dst, size_t dst_len) {
    int32_t ok = 0;
    if (seg) {
        int32_t n = seg->n;
        if (n == 0) {
            ok = 1;
        } else if (n > 0 && seg->samples && dst &&
                   (size_t)n <= dst_len &&
                   (size_t)n <= SIZE_MAX / sizeof(float)) {
            memcpy(dst, seg->samples, (size_t)n * sizeof(float));
            ok = 1;
        }
    }
    SherpaOnnxDestroySpeechSegment(seg);
    return ok;
}

typedef int32_t (*SherpaOnnxBloodAudioProgressCb)(
    const float *samples, size_t n, float progress, void *ctx);

typedef struct BloodTtsCbEnv {
    SherpaOnnxBloodAudioProgressCb cb;
    void *ctx;
} BloodTtsCbEnv;

static int32_t blood_tts_progress_trampoline(
    const float *samples, int32_t n, float progress, void *arg) {
    const BloodTtsCbEnv *env = (const BloodTtsCbEnv *)arg;
    if (!env || !env->cb) {
        return 1;
    }
    float dummy = 0.0f;
    const float *ptr = &dummy;
    size_t len = 0u;
    if (n > 0 && samples) {
        ptr = samples;
        len = (size_t)n;
    }
    return env->cb(ptr, len, progress, env->ctx);
}

static int32_t blood_tts_validate_lens(
    const int32_t *lens, size_t num_sentences, size_t total_items) {
    if (!lens || num_sentences == 0 || total_items == 0) {
        return 0;
    }
    size_t sum = 0;
    for (size_t i = 0; i < num_sentences; ++i) {
        if (lens[i] <= 0) {
            return 0;
        }
        size_t n = (size_t)lens[i];
        if (n > total_items - sum) {
            return 0;
        }
        sum += n;
    }
    return sum == total_items ? 1 : 0;
}

static int32_t blood_tts_prepare_config(
    const RawGenerationMeta *meta, const char *reference_text,
    const char *extra, const float *reference_audio,
    size_t reference_audio_len, const int32_t *phoneme_codepoints,
    size_t phoneme_codepoints_len, const int32_t *phoneme_codepoints_lens,
    size_t phoneme_codepoints_num_sentences, const uint64_t *tokens,
    size_t tokens_len, const int32_t *tokens_lens,
    size_t tokens_num_sentences, SherpaOnnxGenerationConfig *cfg,
    const char ***out_token_array) {
    *out_token_array = NULL;
    memset(cfg, 0, sizeof(*cfg));
    if (!meta) {
        return 0;
    }
    if (reference_audio_len > (size_t)INT32_MAX ||
        phoneme_codepoints_len > (size_t)INT32_MAX ||
        phoneme_codepoints_num_sentences > (size_t)INT32_MAX ||
        tokens_len > (size_t)INT32_MAX ||
        tokens_num_sentences > (size_t)INT32_MAX) {
        return 0;
    }
    if (reference_audio_len > 0 && !reference_audio) {
        return 0;
    }
    if (phoneme_codepoints_len > 0 && !phoneme_codepoints) {
        return 0;
    }
    if (tokens_len > 0 && !tokens) {
        return 0;
    }
    if ((phoneme_codepoints_len > 0) !=
        (phoneme_codepoints_num_sentences > 0)) {
        return 0;
    }
    if ((tokens_len > 0) != (tokens_num_sentences > 0)) {
        return 0;
    }

    int32_t has_codepoints = phoneme_codepoints_len > 0 &&
                             phoneme_codepoints_num_sentences > 0;
    int32_t has_tokens = tokens_len > 0 && tokens_num_sentences > 0;
    if (has_codepoints && has_tokens) {
        return 0;
    }
    if (has_codepoints &&
        !blood_tts_validate_lens(phoneme_codepoints_lens,
                                 phoneme_codepoints_num_sentences,
                                 phoneme_codepoints_len)) {
        return 0;
    }
    if (has_tokens &&
        !blood_tts_validate_lens(tokens_lens, tokens_num_sentences,
                                 tokens_len)) {
        return 0;
    }

    cfg->silence_scale = meta->silence_scale;
    cfg->speed = meta->speed;
    cfg->sid = meta->sid;
    cfg->reference_audio = reference_audio_len > 0 ? reference_audio : NULL;
    cfg->reference_audio_len =
        reference_audio_len > 0 ? (int32_t)reference_audio_len : 0;
    cfg->reference_sample_rate = meta->reference_sample_rate;
    cfg->reference_text = non_empty_or_null(reference_text);
    cfg->num_steps = meta->num_steps;
    cfg->extra = non_empty_or_null(extra);

    if (has_codepoints) {
        cfg->phoneme_codepoints = phoneme_codepoints;
        cfg->phoneme_codepoints_lens = phoneme_codepoints_lens;
        cfg->phoneme_codepoints_num_sentences =
            (int32_t)phoneme_codepoints_num_sentences;
    }
    if (has_tokens) {
        if (tokens_len > SIZE_MAX / sizeof(const char *)) {
            return 0;
        }
        const char **arr =
            (const char **)malloc(tokens_len * sizeof(const char *));
        if (!arr) {
            return 0;
        }
        for (size_t i = 0; i < tokens_len; ++i) {
            if (tokens[i] == 0u) {
                free(arr);
                return 0;
            }
            arr[i] = (const char *)(uintptr_t)tokens[i];
        }
        cfg->tokens = arr;
        cfg->tokens_lens = tokens_lens;
        cfg->tokens_num_sentences = (int32_t)tokens_num_sentences;
        *out_token_array = arr;
    }
    return 1;
}

static const SherpaOnnxGeneratedAudio *blood_tts_store_audio(
    const SherpaOnnxGeneratedAudio *audio, RawWaveMeta *out_meta) {
    if (!audio) {
        return NULL;
    }
    if (audio->n < 0 || (audio->n > 0 && !audio->samples)) {
        SherpaOnnxDestroyOfflineTtsGeneratedAudio(audio);
        return NULL;
    }
    out_meta->sample_rate = audio->sample_rate;
    out_meta->num_samples = audio->n;
    return audio;
}

static void normalize_tts_config(SherpaOnnxOfflineTtsConfig *cfg) {
    cfg->model.vits.model = non_empty_or_null(cfg->model.vits.model);
    cfg->model.vits.lexicon = non_empty_or_null(cfg->model.vits.lexicon);
    cfg->model.vits.tokens = non_empty_or_null(cfg->model.vits.tokens);
    cfg->model.vits.data_dir = non_empty_or_null(cfg->model.vits.data_dir);
    cfg->model.vits.dict_dir = non_empty_or_null(cfg->model.vits.dict_dir);

    cfg->model.matcha.acoustic_model =
        non_empty_or_null(cfg->model.matcha.acoustic_model);
    cfg->model.matcha.vocoder = non_empty_or_null(cfg->model.matcha.vocoder);
    cfg->model.matcha.lexicon = non_empty_or_null(cfg->model.matcha.lexicon);
    cfg->model.matcha.tokens = non_empty_or_null(cfg->model.matcha.tokens);
    cfg->model.matcha.data_dir = non_empty_or_null(cfg->model.matcha.data_dir);
    cfg->model.matcha.dict_dir = non_empty_or_null(cfg->model.matcha.dict_dir);

    cfg->model.kokoro.model = non_empty_or_null(cfg->model.kokoro.model);
    cfg->model.kokoro.voices = non_empty_or_null(cfg->model.kokoro.voices);
    cfg->model.kokoro.tokens = non_empty_or_null(cfg->model.kokoro.tokens);
    cfg->model.kokoro.data_dir = non_empty_or_null(cfg->model.kokoro.data_dir);
    cfg->model.kokoro.dict_dir = non_empty_or_null(cfg->model.kokoro.dict_dir);
    cfg->model.kokoro.lexicon = non_empty_or_null(cfg->model.kokoro.lexicon);
    cfg->model.kokoro.lang = non_empty_or_null(cfg->model.kokoro.lang);

    cfg->model.kitten.model = non_empty_or_null(cfg->model.kitten.model);
    cfg->model.kitten.voices = non_empty_or_null(cfg->model.kitten.voices);
    cfg->model.kitten.tokens = non_empty_or_null(cfg->model.kitten.tokens);
    cfg->model.kitten.data_dir = non_empty_or_null(cfg->model.kitten.data_dir);
    cfg->model.kitten.lexicon = non_empty_or_null(cfg->model.kitten.lexicon);

    cfg->model.zipvoice.tokens = non_empty_or_null(cfg->model.zipvoice.tokens);
    cfg->model.zipvoice.encoder =
        non_empty_or_null(cfg->model.zipvoice.encoder);
    cfg->model.zipvoice.decoder =
        non_empty_or_null(cfg->model.zipvoice.decoder);
    cfg->model.zipvoice.vocoder =
        non_empty_or_null(cfg->model.zipvoice.vocoder);
    cfg->model.zipvoice.data_dir =
        non_empty_or_null(cfg->model.zipvoice.data_dir);
    cfg->model.zipvoice.lexicon =
        non_empty_or_null(cfg->model.zipvoice.lexicon);

    cfg->model.pocket.lm_flow = non_empty_or_null(cfg->model.pocket.lm_flow);
    cfg->model.pocket.lm_main = non_empty_or_null(cfg->model.pocket.lm_main);
    cfg->model.pocket.encoder = non_empty_or_null(cfg->model.pocket.encoder);
    cfg->model.pocket.decoder = non_empty_or_null(cfg->model.pocket.decoder);
    cfg->model.pocket.text_conditioner =
        non_empty_or_null(cfg->model.pocket.text_conditioner);
    cfg->model.pocket.vocab_json =
        non_empty_or_null(cfg->model.pocket.vocab_json);
    cfg->model.pocket.token_scores_json =
        non_empty_or_null(cfg->model.pocket.token_scores_json);

    cfg->model.supertonic.duration_predictor =
        non_empty_or_null(cfg->model.supertonic.duration_predictor);
    cfg->model.supertonic.text_encoder =
        non_empty_or_null(cfg->model.supertonic.text_encoder);
    cfg->model.supertonic.vector_estimator =
        non_empty_or_null(cfg->model.supertonic.vector_estimator);
    cfg->model.supertonic.vocoder =
        non_empty_or_null(cfg->model.supertonic.vocoder);
    cfg->model.supertonic.tts_json =
        non_empty_or_null(cfg->model.supertonic.tts_json);
    cfg->model.supertonic.unicode_indexer =
        non_empty_or_null(cfg->model.supertonic.unicode_indexer);
    cfg->model.supertonic.voice_style =
        non_empty_or_null(cfg->model.supertonic.voice_style);

    cfg->model.provider = non_empty_or_null(cfg->model.provider);
    cfg->rule_fsts = non_empty_or_null(cfg->rule_fsts);
    cfg->rule_fars = non_empty_or_null(cfg->rule_fars);
}

const SherpaOnnxOfflineTts *sherpa_onnx_blood_create_offline_tts(
    const SherpaOnnxOfflineTtsConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOfflineTtsConfig cfg = *in;
    normalize_tts_config(&cfg);
    return SherpaOnnxCreateOfflineTts(&cfg);
}

uint64_t sherpa_onnx_blood_tts_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineTtsConfig);
}

uint64_t sherpa_onnx_blood_tts_model_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineTtsModelConfig);
}

const SherpaOnnxGeneratedAudio *sherpa_onnx_blood_tts_generate(
    const SherpaOnnxOfflineTts *tts, const char *text,
    const RawGenerationMeta *meta, const char *reference_text,
    const char *extra, const float *reference_audio,
    size_t reference_audio_len, const int32_t *phoneme_codepoints,
    size_t phoneme_codepoints_len, const int32_t *phoneme_codepoints_lens,
    size_t phoneme_codepoints_num_sentences, const uint64_t *tokens,
    size_t tokens_len, const int32_t *tokens_lens,
    size_t tokens_num_sentences, RawWaveMeta *out_meta) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_samples = 0;
    }
    if (!tts || !text || !out_meta) {
        return NULL;
    }
    SherpaOnnxGenerationConfig cfg;
    const char **token_array = NULL;
    if (!blood_tts_prepare_config(
            meta, reference_text, extra, reference_audio,
            reference_audio_len, phoneme_codepoints, phoneme_codepoints_len,
            phoneme_codepoints_lens, phoneme_codepoints_num_sentences, tokens,
            tokens_len, tokens_lens, tokens_num_sentences, &cfg,
            &token_array)) {
        return NULL;
    }
    const SherpaOnnxGeneratedAudio *audio =
        SherpaOnnxOfflineTtsGenerateWithConfig(tts, text, &cfg, NULL, NULL);
    free(token_array);
    return blood_tts_store_audio(audio, out_meta);
}

const SherpaOnnxGeneratedAudio *sherpa_onnx_blood_tts_generate_with_progress(
    const SherpaOnnxOfflineTts *tts, const char *text,
    const RawGenerationMeta *meta, const char *reference_text,
    const char *extra, const float *reference_audio,
    size_t reference_audio_len, const int32_t *phoneme_codepoints,
    size_t phoneme_codepoints_len, const int32_t *phoneme_codepoints_lens,
    size_t phoneme_codepoints_num_sentences, const uint64_t *tokens,
    size_t tokens_len, const int32_t *tokens_lens,
    size_t tokens_num_sentences, RawWaveMeta *out_meta,
    SherpaOnnxBloodAudioProgressCb cb, void *ctx) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_samples = 0;
    }
    if (!tts || !text || !out_meta) {
        return NULL;
    }
    SherpaOnnxGenerationConfig cfg;
    const char **token_array = NULL;
    if (!blood_tts_prepare_config(
            meta, reference_text, extra, reference_audio,
            reference_audio_len, phoneme_codepoints, phoneme_codepoints_len,
            phoneme_codepoints_lens, phoneme_codepoints_num_sentences, tokens,
            tokens_len, tokens_lens, tokens_num_sentences, &cfg,
            &token_array)) {
        return NULL;
    }
    BloodTtsCbEnv env = {cb, ctx};
    const SherpaOnnxGeneratedAudio *audio =
        SherpaOnnxOfflineTtsGenerateWithConfig(
            tts, text, &cfg, cb ? blood_tts_progress_trampoline : NULL,
            cb ? &env : NULL);
    free(token_array);
    return blood_tts_store_audio(audio, out_meta);
}

int32_t sherpa_onnx_blood_generated_audio_copy_and_free(
    const SherpaOnnxGeneratedAudio *p, float *dst, size_t dst_len) {
    int32_t ok = 0;
    if (p) {
        int32_t n = p->n;
        if (n == 0) {
            ok = 1;
        } else if (n > 0 && p->samples && dst &&
                   (size_t)n <= dst_len &&
                   (size_t)n <= SIZE_MAX / sizeof(float)) {
            memcpy(dst, p->samples, (size_t)n * sizeof(float));
            ok = 1;
        }
    }
    SherpaOnnxDestroyOfflineTtsGeneratedAudio(p);
    return ok;
}

static void normalize_speech_denoiser_model_config(
    SherpaOnnxOfflineSpeechDenoiserModelConfig *m) {
    m->gtcrn.model = non_empty_or_null(m->gtcrn.model);
    m->provider = non_empty_or_null(m->provider);
    m->dpdfnet.model = non_empty_or_null(m->dpdfnet.model);
    m->voxlock.enroll_model = non_empty_or_null(m->voxlock.enroll_model);
    m->voxlock.chunk_model = non_empty_or_null(m->voxlock.chunk_model);
    m->voxlock.voice_sample = non_empty_or_null(m->voxlock.voice_sample);
}

const SherpaOnnxOfflineSpeechDenoiser *
sherpa_onnx_blood_create_offline_speech_denoiser(
    const SherpaOnnxOfflineSpeechDenoiserConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOfflineSpeechDenoiserConfig cfg = *in;
    normalize_speech_denoiser_model_config(&cfg.model);
    return SherpaOnnxCreateOfflineSpeechDenoiser(&cfg);
}

const SherpaOnnxOnlineSpeechDenoiser *
sherpa_onnx_blood_create_online_speech_denoiser(
    const SherpaOnnxOnlineSpeechDenoiserConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOnlineSpeechDenoiserConfig cfg = *in;
    normalize_speech_denoiser_model_config(&cfg.model);
    return SherpaOnnxCreateOnlineSpeechDenoiser(&cfg);
}

uint64_t sherpa_onnx_blood_offline_speech_denoiser_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineSpeechDenoiserConfig);
}

uint64_t sherpa_onnx_blood_online_speech_denoiser_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOnlineSpeechDenoiserConfig);
}

static const SherpaOnnxDenoisedAudio *blood_denoised_audio_store(
    const SherpaOnnxDenoisedAudio *audio, RawWaveMeta *out_meta) {
    if (!audio) {
        return NULL;
    }
    if (audio->n < 0 || (audio->n > 0 && !audio->samples)) {
        SherpaOnnxDestroyDenoisedAudio(audio);
        return NULL;
    }
    out_meta->sample_rate = audio->sample_rate;
    out_meta->num_samples = audio->n;
    return audio;
}

const SherpaOnnxDenoisedAudio *sherpa_onnx_blood_offline_speech_denoiser_run(
    const SherpaOnnxOfflineSpeechDenoiser *sd, const float *samples, size_t n,
    int32_t sample_rate, RawWaveMeta *out_meta) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_samples = 0;
    }
    if (!sd || !out_meta || n > (size_t)INT32_MAX ||
        (n > 0 && !samples)) {
        return NULL;
    }
    const SherpaOnnxDenoisedAudio *audio =
        SherpaOnnxOfflineSpeechDenoiserRun(sd, samples, (int32_t)n, sample_rate);
    return blood_denoised_audio_store(audio, out_meta);
}

const SherpaOnnxDenoisedAudio *sherpa_onnx_blood_online_speech_denoiser_run(
    const SherpaOnnxOnlineSpeechDenoiser *sd, const float *samples, size_t n,
    int32_t sample_rate, RawWaveMeta *out_meta) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_samples = 0;
    }
    if (!sd || !out_meta || n > (size_t)INT32_MAX ||
        (n > 0 && !samples)) {
        return NULL;
    }
    const SherpaOnnxDenoisedAudio *audio =
        SherpaOnnxOnlineSpeechDenoiserRun(sd, samples, (int32_t)n, sample_rate);
    return blood_denoised_audio_store(audio, out_meta);
}

const SherpaOnnxDenoisedAudio *sherpa_onnx_blood_online_speech_denoiser_flush(
    const SherpaOnnxOnlineSpeechDenoiser *sd, RawWaveMeta *out_meta) {
    if (out_meta) {
        out_meta->sample_rate = 0;
        out_meta->num_samples = 0;
    }
    if (!sd || !out_meta) {
        return NULL;
    }
    const SherpaOnnxDenoisedAudio *audio = SherpaOnnxOnlineSpeechDenoiserFlush(sd);
    return blood_denoised_audio_store(audio, out_meta);
}

int32_t sherpa_onnx_blood_denoised_audio_copy_and_free(
    const SherpaOnnxDenoisedAudio *p, float *dst, size_t dst_len) {
    int32_t ok = 0;
    if (p) {
        int32_t n = p->n;
        if (n == 0) {
            ok = 1;
        } else if (n > 0 && p->samples && dst &&
                   (size_t)n <= dst_len &&
                   (size_t)n <= SIZE_MAX / sizeof(float)) {
            memcpy(dst, p->samples, (size_t)n * sizeof(float));
            ok = 1;
        }
    }
    SherpaOnnxDestroyDenoisedAudio(p);
    return ok;
}

// ---------------------------------------------------------------
// Audio tagging
// ---------------------------------------------------------------

const SherpaOnnxAudioTagging *sherpa_onnx_blood_create_audio_tagging(
    const SherpaOnnxAudioTaggingConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxAudioTaggingConfig cfg = *in;
    cfg.model.zipformer.model = non_empty_or_null(cfg.model.zipformer.model);
    cfg.model.ced = non_empty_or_null(cfg.model.ced);
    cfg.model.provider = non_empty_or_null(cfg.model.provider);
    cfg.labels = non_empty_or_null(cfg.labels);
    return SherpaOnnxCreateAudioTagging(&cfg);
}

uint64_t sherpa_onnx_blood_audio_tagging_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxAudioTaggingConfig);
}

const SherpaOnnxAudioEvent *const *sherpa_onnx_blood_audio_tagging_compute(
    const SherpaOnnxAudioTagging *tagger, const SherpaOnnxOfflineStream *s,
    int32_t top_k, uint64_t *out_count) {
    if (out_count) {
        *out_count = 0;
    }
    if (!tagger || !s || !out_count) {
        return NULL;
    }
    const SherpaOnnxAudioEvent *const *events =
        SherpaOnnxAudioTaggingCompute(tagger, s, top_k);
    if (!events) {
        return NULL;
    }
    uint64_t n = 0;
    while (events[n]) {
        ++n;
    }
    *out_count = n;
    return events;
}

const char *sherpa_onnx_blood_audio_events_get(
    const SherpaOnnxAudioEvent *const *events, uint64_t index, uint64_t count,
    int32_t *out_index, float *out_prob) {
    if (!events || !out_index || !out_prob || index >= count || !events[index]) {
        return NULL;
    }
    *out_index = events[index]->index;
    *out_prob = events[index]->prob;
    return events[index]->name ? events[index]->name : "";
}

// ---------------------------------------------------------------
// Spoken language identification
// ---------------------------------------------------------------

const SherpaOnnxSpokenLanguageIdentification *sherpa_onnx_blood_create_slid(
    const SherpaOnnxSpokenLanguageIdentificationConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxSpokenLanguageIdentificationConfig cfg = *in;
    cfg.whisper.encoder = non_empty_or_null(cfg.whisper.encoder);
    cfg.whisper.decoder = non_empty_or_null(cfg.whisper.decoder);
    cfg.provider = non_empty_or_null(cfg.provider);
    return SherpaOnnxCreateSpokenLanguageIdentification(&cfg);
}

uint64_t sherpa_onnx_blood_slid_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxSpokenLanguageIdentificationConfig);
}

const char *sherpa_onnx_blood_slid_result_lang(
    const SherpaOnnxSpokenLanguageIdentificationResult *r) {
    return (r && r->lang) ? r->lang : NULL;
}

// ---------------------------------------------------------------
// Punctuation
// ---------------------------------------------------------------

const SherpaOnnxOfflinePunctuation *sherpa_onnx_blood_create_offline_punctuation(
    const SherpaOnnxOfflinePunctuationConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOfflinePunctuationConfig cfg = *in;
    cfg.model.ct_transformer = non_empty_or_null(cfg.model.ct_transformer);
    cfg.model.provider = non_empty_or_null(cfg.model.provider);
    return SherpaOnnxCreateOfflinePunctuation(&cfg);
}

const SherpaOnnxOnlinePunctuation *sherpa_onnx_blood_create_online_punctuation(
    const SherpaOnnxOnlinePunctuationConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOnlinePunctuationConfig cfg = *in;
    cfg.model.cnn_bilstm = non_empty_or_null(cfg.model.cnn_bilstm);
    cfg.model.bpe_vocab = non_empty_or_null(cfg.model.bpe_vocab);
    cfg.model.provider = non_empty_or_null(cfg.model.provider);
    return SherpaOnnxCreateOnlinePunctuation(&cfg);
}

uint64_t sherpa_onnx_blood_offline_punctuation_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflinePunctuationConfig);
}

uint64_t sherpa_onnx_blood_online_punctuation_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOnlinePunctuationConfig);
}

// ---------------------------------------------------------------
// Speaker embedding
// ---------------------------------------------------------------

const SherpaOnnxSpeakerEmbeddingExtractor *
sherpa_onnx_blood_create_speaker_embedding_extractor(
    const SherpaOnnxSpeakerEmbeddingExtractorConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxSpeakerEmbeddingExtractorConfig cfg = *in;
    cfg.model = non_empty_or_null(cfg.model);
    cfg.provider = non_empty_or_null(cfg.provider);
    return SherpaOnnxCreateSpeakerEmbeddingExtractor(&cfg);
}

uint64_t sherpa_onnx_blood_speaker_embedding_extractor_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxSpeakerEmbeddingExtractorConfig);
}

int32_t sherpa_onnx_blood_speaker_embedding_extractor_compute(
    const SherpaOnnxSpeakerEmbeddingExtractor *p,
    const SherpaOnnxOnlineStream *s, float *dst, size_t dst_len) {
    if (!p || !s || !dst) {
        return 0;
    }
    int32_t dim = SherpaOnnxSpeakerEmbeddingExtractorDim(p);
    if (dim <= 0 || (size_t)dim > dst_len ||
        (size_t)dim > SIZE_MAX / sizeof(float)) {
        return 0;
    }
    const float *v = SherpaOnnxSpeakerEmbeddingExtractorComputeEmbedding(p, s);
    if (!v) {
        return 0;
    }
    memcpy(dst, v, (size_t)dim * sizeof(float));
    SherpaOnnxSpeakerEmbeddingExtractorDestroyEmbedding(v);
    return 1;
}

int32_t sherpa_onnx_blood_speaker_manager_get_embedding(
    const SherpaOnnxSpeakerEmbeddingManager *p, const char *name, float *dst,
    size_t dst_len) {
    if (!p || !name || !dst) {
        return -1;
    }
    int32_t dim = SherpaOnnxSpeakerEmbeddingManagerDim(p);
    if (dim <= 0 || (size_t)dim > dst_len ||
        (size_t)dim > SIZE_MAX / sizeof(float)) {
        return -1;
    }
    const float *v = SherpaOnnxSpeakerEmbeddingManagerGetEmbedding(p, name);
    if (!v) {
        return 0;
    }
    memcpy(dst, v, (size_t)dim * sizeof(float));
    SherpaOnnxSpeakerEmbeddingManagerDestroyEmbedding(v);
    return 1;
}

const SherpaOnnxSpeakerEmbeddingManagerBestMatchesResult *
sherpa_onnx_blood_speaker_manager_best_matches(
    const SherpaOnnxSpeakerEmbeddingManager *p, const float *v, float threshold,
    int32_t n, uint64_t *out_count) {
    if (out_count) {
        *out_count = 0;
    }
    if (!p || !v || !out_count) {
        return NULL;
    }
    const SherpaOnnxSpeakerEmbeddingManagerBestMatchesResult *r =
        SherpaOnnxSpeakerEmbeddingManagerGetBestMatches(p, v, threshold, n);
    if (!r) {
        return NULL;
    }
    if (r->count < 0 || (r->count > 0 && !r->matches)) {
        SherpaOnnxSpeakerEmbeddingManagerFreeBestMatches(r);
        return NULL;
    }
    *out_count = (uint64_t)r->count;
    return r;
}

const char *sherpa_onnx_blood_speaker_best_matches_get(
    const SherpaOnnxSpeakerEmbeddingManagerBestMatchesResult *r, uint64_t index,
    float *out_score) {
    if (!r || !out_score || r->count <= 0 || !r->matches ||
        index >= (uint64_t)r->count) {
        return NULL;
    }
    *out_score = r->matches[index].score;
    return r->matches[index].name ? r->matches[index].name : "";
}

const char *const *sherpa_onnx_blood_speaker_manager_all_speakers(
    const SherpaOnnxSpeakerEmbeddingManager *p, uint64_t *out_count) {
    if (out_count) {
        *out_count = 0;
    }
    if (!p || !out_count) {
        return NULL;
    }
    const char *const *names = SherpaOnnxSpeakerEmbeddingManagerGetAllSpeakers(p);
    if (!names) {
        return NULL;
    }
    uint64_t n = 0;
    while (names[n]) {
        ++n;
    }
    *out_count = n;
    return names;
}

const char *sherpa_onnx_blood_speaker_all_speakers_get(
    const char *const *names, uint64_t index, uint64_t count) {
    if (!names || index >= count || !names[index]) {
        return NULL;
    }
    return names[index];
}

// ---------------------------------------------------------------
// Speaker diarization
// ---------------------------------------------------------------

static void normalize_offline_diarization_config(
    SherpaOnnxOfflineSpeakerDiarizationConfig *cfg) {
    cfg->segmentation.pyannote.model =
        non_empty_or_null(cfg->segmentation.pyannote.model);
    cfg->segmentation.provider =
        non_empty_or_null(cfg->segmentation.provider);
    cfg->embedding.model = non_empty_or_null(cfg->embedding.model);
    cfg->embedding.provider = non_empty_or_null(cfg->embedding.provider);
}

const SherpaOnnxOfflineSpeakerDiarization *
sherpa_onnx_blood_create_offline_diarization(
    const SherpaOnnxOfflineSpeakerDiarizationConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOfflineSpeakerDiarizationConfig cfg = *in;
    normalize_offline_diarization_config(&cfg);
    return SherpaOnnxCreateOfflineSpeakerDiarization(&cfg);
}

void sherpa_onnx_blood_offline_diarization_set_config(
    const SherpaOnnxOfflineSpeakerDiarization *sd,
    const SherpaOnnxOfflineSpeakerDiarizationConfig *in) {
    if (!sd || !in) {
        return;
    }
    SherpaOnnxOfflineSpeakerDiarizationConfig cfg = *in;
    normalize_offline_diarization_config(&cfg);
    SherpaOnnxOfflineSpeakerDiarizationSetConfig(sd, &cfg);
}

uint64_t sherpa_onnx_blood_offline_diarization_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineSpeakerDiarizationConfig);
}

typedef int32_t (*SherpaOnnxBloodDiarizationProgressCb)(
    int32_t num_processed_chunks, int32_t num_total_chunks, void *ctx);

typedef struct BloodDiarizationCbEnv {
    SherpaOnnxBloodDiarizationProgressCb cb;
    void *ctx;
} BloodDiarizationCbEnv;

static int32_t blood_diarization_progress_trampoline(
    int32_t num_processed_chunks, int32_t num_total_chunks, void *arg) {
    const BloodDiarizationCbEnv *env = (const BloodDiarizationCbEnv *)arg;
    if (!env || !env->cb) {
        return 0;
    }
    return env->cb(num_processed_chunks, num_total_chunks, env->ctx);
}

static const SherpaOnnxOfflineSpeakerDiarizationResult *
blood_store_offline_diarization_result(
    const SherpaOnnxOfflineSpeakerDiarizationResult *r,
    RawOfflineDiarizationMeta *out_meta) {
    if (out_meta) {
        out_meta->num_speakers = 0;
        out_meta->num_segments = 0;
    }
    if (!r) {
        return NULL;
    }
    if (!out_meta) {
        SherpaOnnxOfflineSpeakerDiarizationDestroyResult(r);
        return NULL;
    }
    int32_t num_speakers =
        SherpaOnnxOfflineSpeakerDiarizationResultGetNumSpeakers(r);
    int32_t num_segments =
        SherpaOnnxOfflineSpeakerDiarizationResultGetNumSegments(r);
    if (num_speakers < 0 || num_segments < 0) {
        SherpaOnnxOfflineSpeakerDiarizationDestroyResult(r);
        return NULL;
    }
    out_meta->num_speakers = num_speakers;
    out_meta->num_segments = num_segments;
    return r;
}

const SherpaOnnxOfflineSpeakerDiarizationResult *
sherpa_onnx_blood_offline_diarization_process(
    const SherpaOnnxOfflineSpeakerDiarization *sd, const float *samples,
    size_t n, RawOfflineDiarizationMeta *out_meta) {
    if (out_meta) {
        out_meta->num_speakers = 0;
        out_meta->num_segments = 0;
    }
    if (!sd || n > (size_t)INT32_MAX || (n > 0 && !samples)) {
        return NULL;
    }
    return blood_store_offline_diarization_result(
        SherpaOnnxOfflineSpeakerDiarizationProcess(sd, samples, (int32_t)n),
        out_meta);
}

const SherpaOnnxOfflineSpeakerDiarizationResult *
sherpa_onnx_blood_offline_diarization_process_with_callback(
    const SherpaOnnxOfflineSpeakerDiarization *sd, const float *samples,
    size_t n, RawOfflineDiarizationMeta *out_meta,
    SherpaOnnxBloodDiarizationProgressCb cb, void *ctx) {
    if (out_meta) {
        out_meta->num_speakers = 0;
        out_meta->num_segments = 0;
    }
    if (!sd || n > (size_t)INT32_MAX || (n > 0 && !samples)) {
        return NULL;
    }
    BloodDiarizationCbEnv env = {cb, ctx};
    return blood_store_offline_diarization_result(
        SherpaOnnxOfflineSpeakerDiarizationProcessWithCallback(
            sd, samples, (int32_t)n,
            cb ? blood_diarization_progress_trampoline : NULL,
            cb ? &env : NULL),
        out_meta);
}

const SherpaOnnxOfflineSpeakerDiarizationResult *
sherpa_onnx_blood_offline_diarization_process_stream(
    const SherpaOnnxOfflineSpeakerDiarization *sd,
    const SherpaOnnxOfflineStream *stream, RawOfflineDiarizationMeta *out_meta) {
    if (out_meta) {
        out_meta->num_speakers = 0;
        out_meta->num_segments = 0;
    }
    if (!sd || !stream) {
        return NULL;
    }
    return blood_store_offline_diarization_result(
        SherpaOnnxOfflineSpeakerDiarizationProcessStream(sd, stream), out_meta);
}

const SherpaOnnxOfflineSpeakerDiarizationResult *
sherpa_onnx_blood_offline_diarization_process_stream_with_callback(
    const SherpaOnnxOfflineSpeakerDiarization *sd,
    const SherpaOnnxOfflineStream *stream, RawOfflineDiarizationMeta *out_meta,
    SherpaOnnxBloodDiarizationProgressCb cb, void *ctx) {
    if (out_meta) {
        out_meta->num_speakers = 0;
        out_meta->num_segments = 0;
    }
    if (!sd || !stream) {
        return NULL;
    }
    BloodDiarizationCbEnv env = {cb, ctx};
    return blood_store_offline_diarization_result(
        SherpaOnnxOfflineSpeakerDiarizationProcessStreamWithCallback(
            sd, stream, cb ? blood_diarization_progress_trampoline : NULL,
            cb ? &env : NULL),
        out_meta);
}

int32_t sherpa_onnx_blood_offline_diarization_copy_segments_and_free(
    const SherpaOnnxOfflineSpeakerDiarizationResult *r,
    SherpaOnnxOfflineSpeakerDiarizationSegment *dst, size_t dst_len) {
    int32_t ok = 0;
    if (r) {
        int32_t n = SherpaOnnxOfflineSpeakerDiarizationResultGetNumSegments(r);
        if (n == 0) {
            ok = 1;
        } else if (n > 0 && (size_t)n <= dst_len && dst &&
                   (size_t)n <= SIZE_MAX / sizeof(*dst)) {
            const SherpaOnnxOfflineSpeakerDiarizationSegment *segs =
                SherpaOnnxOfflineSpeakerDiarizationResultSortByStartTime(r);
            if (segs) {
                memcpy(dst, segs, (size_t)n * sizeof(*dst));
                ok = 1;
            }
            SherpaOnnxOfflineSpeakerDiarizationDestroySegment(segs);
        }
    }
    SherpaOnnxOfflineSpeakerDiarizationDestroyResult(r);
    return ok;
}

// ---------------------------------------------------------------
// Source separation
// ---------------------------------------------------------------

const SherpaOnnxOfflineSourceSeparation *
sherpa_onnx_blood_create_source_separation(
    const SherpaOnnxOfflineSourceSeparationConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOfflineSourceSeparationConfig cfg = *in;
    cfg.model.spleeter.vocals = non_empty_or_null(cfg.model.spleeter.vocals);
    cfg.model.spleeter.accompaniment =
        non_empty_or_null(cfg.model.spleeter.accompaniment);
    cfg.model.uvr.model = non_empty_or_null(cfg.model.uvr.model);
    cfg.model.provider = non_empty_or_null(cfg.model.provider);
    return SherpaOnnxCreateOfflineSourceSeparation(&cfg);
}

uint64_t sherpa_onnx_blood_source_separation_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineSourceSeparationConfig);
}

typedef int32_t (*SherpaOnnxBloodSourceSeparationProgressCb)(
    int32_t done, int32_t total, void *ctx);

typedef struct BloodSourceSeparationCbEnv {
    SherpaOnnxBloodSourceSeparationProgressCb cb;
    void *ctx;
} BloodSourceSeparationCbEnv;

static int32_t blood_source_separation_progress_trampoline(
    int32_t done, int32_t total, void *arg) {
    const BloodSourceSeparationCbEnv *env =
        (const BloodSourceSeparationCbEnv *)arg;
    if (!env || !env->cb) {
        return 0;
    }
    return env->cb(done, total, env->ctx);
}

static const SherpaOnnxSourceSeparationOutput *blood_run_source_separation(
    const SherpaOnnxOfflineSourceSeparation *ss, const float *flat,
    size_t flat_len, int32_t num_channels, int32_t num_samples,
    int32_t sample_rate, RawSourceSeparationMeta *out_meta,
    SherpaOnnxOfflineSourceSeparationProgressCallback cb, void *arg) {
    if (out_meta) {
        out_meta->num_stems = 0;
        out_meta->sample_rate = 0;
    }
    if (!ss || !out_meta || num_channels <= 0 || num_samples <= 0 ||
        sample_rate <= 0) {
        return NULL;
    }
    size_t u_nc = (size_t)num_channels;
    size_t u_ns = (size_t)num_samples;
    if (u_nc > SIZE_MAX / u_ns) {
        return NULL;
    }
    if (u_nc * u_ns != flat_len) {
        return NULL;
    }
    if (flat_len > 0 && !flat) {
        return NULL;
    }
    if (u_nc > SIZE_MAX / sizeof(const float *)) {
        return NULL;
    }
    const float *stack_ptrs[64];
    const float **ptrs = stack_ptrs;
    if (u_nc > 64) {
        ptrs = (const float **)malloc(u_nc * sizeof(const float *));
        if (!ptrs) {
            return NULL;
        }
    }
    for (size_t c = 0; c < u_nc; ++c) {
        ptrs[c] = flat + c * u_ns;
    }
    const SherpaOnnxSourceSeparationOutput *out =
        cb ? SherpaOnnxOfflineSourceSeparationProcessWithCallback(
                 ss, ptrs, num_channels, num_samples, sample_rate, cb, arg)
           : SherpaOnnxOfflineSourceSeparationProcess(
                 ss, ptrs, num_channels, num_samples, sample_rate);
    if (ptrs != stack_ptrs) {
        free(ptrs);
    }
    if (!out) {
        return NULL;
    }
    if (out->num_stems < 0 || (out->num_stems > 0 && !out->stems)) {
        SherpaOnnxDestroySourceSeparationOutput(out);
        return NULL;
    }
    out_meta->num_stems = out->num_stems;
    out_meta->sample_rate = out->sample_rate;
    return out;
}

const SherpaOnnxSourceSeparationOutput *
sherpa_onnx_blood_source_separation_process(
    const SherpaOnnxOfflineSourceSeparation *ss, const float *flat,
    size_t flat_len, int32_t num_channels, int32_t num_samples,
    int32_t sample_rate, RawSourceSeparationMeta *out_meta) {
    return blood_run_source_separation(ss, flat, flat_len, num_channels,
                                       num_samples, sample_rate, out_meta, NULL,
                                       NULL);
}

const SherpaOnnxSourceSeparationOutput *
sherpa_onnx_blood_source_separation_process_with_callback(
    const SherpaOnnxOfflineSourceSeparation *ss, const float *flat,
    size_t flat_len, int32_t num_channels, int32_t num_samples,
    int32_t sample_rate, RawSourceSeparationMeta *out_meta,
    SherpaOnnxBloodSourceSeparationProgressCb cb, void *ctx) {
    BloodSourceSeparationCbEnv env = {cb, ctx};
    return blood_run_source_separation(
        ss, flat, flat_len, num_channels, num_samples, sample_rate, out_meta,
        cb ? blood_source_separation_progress_trampoline : NULL,
        cb ? &env : NULL);
}

int32_t sherpa_onnx_blood_source_separation_stem_meta(
    const SherpaOnnxSourceSeparationOutput *out, uint64_t stem_idx,
    int32_t *out_num_channels, int32_t *out_num_samples) {
    if (out_num_channels) {
        *out_num_channels = 0;
    }
    if (out_num_samples) {
        *out_num_samples = 0;
    }
    if (!out || !out_num_channels || !out_num_samples || out->num_stems <= 0 ||
        !out->stems || stem_idx >= (uint64_t)out->num_stems) {
        return 0;
    }
    const SherpaOnnxSourceSeparationStem *stem = &out->stems[stem_idx];
    if (stem->num_channels < 0 || stem->n < 0 ||
        (stem->num_channels > 0 && !stem->samples)) {
        return 0;
    }
    *out_num_channels = stem->num_channels;
    *out_num_samples = stem->n;
    return 1;
}

int32_t sherpa_onnx_blood_source_separation_stem_copy_channel(
    const SherpaOnnxSourceSeparationOutput *out, uint64_t stem_idx,
    uint64_t ch_idx, float *dst, size_t dst_len) {
    if (!out || out->num_stems <= 0 || !out->stems ||
        stem_idx >= (uint64_t)out->num_stems) {
        return 0;
    }
    const SherpaOnnxSourceSeparationStem *stem = &out->stems[stem_idx];
    if (stem->num_channels <= 0 || !stem->samples || stem->n < 0 ||
        ch_idx >= (uint64_t)stem->num_channels) {
        return 0;
    }
    int32_t n = stem->n;
    if (n == 0) {
        return 1;
    }
    const float *src = stem->samples[ch_idx];
    if (!src || !dst || (size_t)n > dst_len ||
        (size_t)n > SIZE_MAX / sizeof(float)) {
        return 0;
    }
    memcpy(dst, src, (size_t)n * sizeof(float));
    return 1;
}

// ---------------------------------------------------------------
// Forced alignment
// ---------------------------------------------------------------

const SherpaOnnxForcedAligner *sherpa_onnx_blood_create_forced_aligner(
    const SherpaOnnxForcedAlignerConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxForcedAlignerConfig cfg = *in;
    cfg.model_dir = non_empty_or_null(cfg.model_dir);
    cfg.lexicon = non_empty_or_null(cfg.lexicon);
    return SherpaOnnxCreateForcedAligner(&cfg);
}

uint64_t sherpa_onnx_blood_forced_aligner_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxForcedAlignerConfig);
}

const char *sherpa_onnx_blood_forced_alignment_meta(
    const SherpaOnnxForcedAlignmentResult *r, float *out_duration,
    int32_t *out_num_tiers) {
    if (out_duration) {
        *out_duration = 0.0f;
    }
    if (out_num_tiers) {
        *out_num_tiers = 0;
    }
    if (!r || !out_duration || !out_num_tiers) {
        return NULL;
    }
    if (r->num_tiers < 0 || (r->num_tiers > 0 && !r->tiers)) {
        return NULL;
    }
    *out_duration = r->duration;
    *out_num_tiers = r->num_tiers;
    return r->textgrid ? r->textgrid : "";
}

const char *sherpa_onnx_blood_forced_alignment_tier_meta(
    const SherpaOnnxForcedAlignmentResult *r, uint64_t tier_idx,
    int32_t *out_num_intervals) {
    if (out_num_intervals) {
        *out_num_intervals = 0;
    }
    if (!r || !out_num_intervals || r->num_tiers <= 0 || !r->tiers ||
        tier_idx >= (uint64_t)r->num_tiers) {
        return NULL;
    }
    const SherpaOnnxForcedAlignmentTier *t = &r->tiers[tier_idx];
    if (t->num_intervals < 0 || (t->num_intervals > 0 && !t->intervals)) {
        return NULL;
    }
    *out_num_intervals = t->num_intervals;
    return t->name ? t->name : "";
}

const char *sherpa_onnx_blood_forced_alignment_interval_get(
    const SherpaOnnxForcedAlignmentResult *r, uint64_t tier_idx,
    uint64_t interval_idx, float *out_start, float *out_end) {
    if (out_start) {
        *out_start = 0.0f;
    }
    if (out_end) {
        *out_end = 0.0f;
    }
    if (!r || !out_start || !out_end || r->num_tiers <= 0 || !r->tiers ||
        tier_idx >= (uint64_t)r->num_tiers) {
        return NULL;
    }
    const SherpaOnnxForcedAlignmentTier *t = &r->tiers[tier_idx];
    if (t->num_intervals <= 0 || !t->intervals ||
        interval_idx >= (uint64_t)t->num_intervals) {
        return NULL;
    }
    const SherpaOnnxForcedAlignmentInterval *iv = &t->intervals[interval_idx];
    *out_start = iv->start;
    *out_end = iv->end;
    return iv->text ? iv->text : "";
}

// ---------------------------------------------------------------
// Offline diacritization
// ---------------------------------------------------------------

const SherpaOnnxOfflineDiacritization *
sherpa_onnx_blood_create_offline_diacritization(
    const SherpaOnnxOfflineDiacritizationConfig *in) {
    if (!in) {
        return NULL;
    }
    SherpaOnnxOfflineDiacritizationConfig cfg = *in;
    cfg.model.catt_encoder = non_empty_or_null(cfg.model.catt_encoder);
    cfg.model.catt_decoder = non_empty_or_null(cfg.model.catt_decoder);
    cfg.model.provider = non_empty_or_null(cfg.model.provider);
    return SherpaOnnxCreateOfflineDiacritization(&cfg);
}

uint64_t sherpa_onnx_blood_offline_diacritization_config_sizeof(void) {
    return (uint64_t)sizeof(SherpaOnnxOfflineDiacritizationConfig);
}
