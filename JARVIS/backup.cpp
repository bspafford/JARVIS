/*
#include <iostream>
#include <vector>
#include <string>
#include <thread>

#define GGML_CUDA 1
#include "whisper.h"
#include "loadAudioFiles.h"
#include "ggml-cuda.h"

#define MINIMP3_IMPLEMENTATION
#define MINIMP3_EX_IMPLEMENTATION
#include "minimp3.h"
#include "minimp3_ex.h"


// Note that the whisper-cli example currently runs only with 16-bit WAV files, so make sure to convert your input before running the tool. For example, you can use ffmpeg like this:

int main() {
    ggml_backend_load_all();

    std::string model = "small.en";
    const char* model_path = "C:/CPPLibraries/whisper.cpp/models/ggml-small.en.bin";
    const char* audio_path = "C:/CPPLibraries/whisper.cpp/samples/jfk.mp3";
    int num_threads = std::thread::hardware_concurrency();
    bool translate = false;

    // whisper init
    struct whisper_context_params cparams = whisper_context_default_params();
    cparams.use_gpu    = true;
    cparams.flash_attn = false;
    cparams.gpu_device = 0; // your RTX 3080
    cparams.dtw_token_timestamps = true;
    cparams.dtw_aheads_preset = WHISPER_AHEADS_NONE;

    if (model == "tiny")      cparams.dtw_aheads_preset = WHISPER_AHEADS_TINY;
    if (model == "tiny.en")   cparams.dtw_aheads_preset = WHISPER_AHEADS_TINY_EN;
    if (model == "base")      cparams.dtw_aheads_preset = WHISPER_AHEADS_BASE;
    if (model == "base.en")   cparams.dtw_aheads_preset = WHISPER_AHEADS_BASE_EN;
    if (model == "small")     cparams.dtw_aheads_preset = WHISPER_AHEADS_SMALL;
    if (model == "small.en")  cparams.dtw_aheads_preset = WHISPER_AHEADS_SMALL_EN;
    if (model == "medium")    cparams.dtw_aheads_preset = WHISPER_AHEADS_MEDIUM;
    if (model == "medium.en") cparams.dtw_aheads_preset = WHISPER_AHEADS_MEDIUM_EN;
    if (model == "large.v1")  cparams.dtw_aheads_preset = WHISPER_AHEADS_LARGE_V1;
    if (model == "large.v2")  cparams.dtw_aheads_preset = WHISPER_AHEADS_LARGE_V2;
    if (model == "large.v3")  cparams.dtw_aheads_preset = WHISPER_AHEADS_LARGE_V3;
    if (model == "large.v3.turbo")  cparams.dtw_aheads_preset = WHISPER_AHEADS_LARGE_V3_TURBO;

    if (cparams.dtw_aheads_preset == WHISPER_AHEADS_NONE) {
        fprintf(stderr, "error: unknown DTW preset\n");
        return 3;
    }

    whisper_context* ctx = whisper_init_from_file_with_params(model_path, cparams);
    if (!ctx) {
        std::cerr << "Failed to load model\n";
        return 1;
    }

    std::vector<float> audio = loadAudio(audio_path);
    std::cout << "Loaded audio: " << audio.size() << " samples\n";

    // Prepare parameters
    whisper_full_params params = whisper_full_default_params(WHISPER_SAMPLING_GREEDY);
    params.translate = translate;
    params.print_special = false;
    params.print_progress = false;
    params.print_realtime = false;
    params.no_context = true;   // skip building previous context
    params.single_segment = false;

    // Run multi-threaded transcription
    if (whisper_full_parallel(ctx, params, audio.data(), (int)audio.size(), num_threads)) {
        std::cerr << "Transcription failed\n";
        whisper_free(ctx);
        return 1;
    }

    int n_segments = whisper_full_n_segments(ctx);
    for (int i = 0; i < n_segments; i++) {
        const char* text = whisper_full_get_segment_text(ctx, i);
        std::cout << text;
    }

    whisper_free(ctx);
    return 0;
}
*/