#pragma once

#include <cmath>
#include <algorithm>
#include <fstream>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>
#include <cstring>
#include <cfloat>
#include <iostream>
#include <io.h>
#include <fcntl.h>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "common.h"
#include "common-whisper.h"

#include "whisper.h"
#include "grammar-parser.h"

class AudioParser {
public:
	static std::string parseAudio(std::string audioPath);
	static std::string parseAudio(std::vector<float> audioData);
	static void whisper_print_segment_callback(struct whisper_context* ctx, struct whisper_state* /*state*/, int n_new, void* user_data);

private:
	static inline std::string result;
};