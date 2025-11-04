#pragma once

#include <string>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <thread>
#include <vector>
#include <iostream>
#include <common-sdl.h>
#include <common.h>
#include <common-whisper.h>
#include <whisper.h>

// command-line parameters
struct whisper_params {
	int32_t n_threads = std::min(4, (int32_t)std::thread::hardware_concurrency());
	int32_t step_ms = 3000;
	int32_t length_ms = 10000;
	int32_t keep_ms = 200;
	int32_t capture_id = -1;
	int32_t max_tokens = 32;
	int32_t audio_ctx = 0;
	int32_t beam_size = -1;

	float vad_thold = 0.6f;
	float freq_thold = 100.0f;

	bool translate = false;
	bool no_fallback = false;
	bool print_special = false;
	bool no_context = true;
	bool no_timestamps = false;
	bool tinydiarize = false;
	bool save_audio = false; // save audio to wav file
	bool use_gpu = true;
	bool flash_attn = true;

	std::string language = "en";
	std::string model = "C:/CPPLibraries/whisper.cpp/models/ggml-large-v3-turbo.bin";
	std::string fname_out;
};

class Stream {
public:
	static int init();
	static void streamLoop();
	static void destroy();

	static std::vector<float> getPcmf32_new();

private:
	// if user is talking
	static inline std::string talkingLog;
	static inline bool isTalking = false;
	static inline std::chrono::steady_clock::time_point lastSpeechTime = std::chrono::steady_clock::now();

	static inline std::string model;
	static inline std::string language;

	static inline bool is_running = false;
	static inline bool use_vad = false;
	static inline audio_async* audio;
	static inline whisper_params params;
	static inline std::vector<float> pcmf32;
	static inline std::vector<float> pcmf32_old;
	static inline std::vector<float> pcmf32_new;
	static inline int n_samples_step;
	static inline int n_samples_len;
	static inline int n_samples_keep;
	static inline int n_samples_30s;
	static inline int n_new_line;
	static inline struct whisper_context* ctx;
	static inline std::chrono::high_resolution_clock::time_point t_last;
	static inline std::chrono::high_resolution_clock::time_point t_start;
	static inline std::vector<whisper_token> prompt_tokens;
	static inline int n_iter;
	static inline std::ofstream fout;
};