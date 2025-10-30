#pragma once

#include <vector>

#include "miniaudio.h"

class AudioRecorder {
public:
	static std::vector<float> start();
	static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);

private:
	static inline std::vector<float> g_samples;
};