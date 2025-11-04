#pragma once

#include <string>
#include <queue>
#include <mutex>
#include <functional>
#include "miniaudio.h"

class TTS {
public:
	// returns the path
	static void textToSpeech(std::string text);
	static void playAudioFile(std::string path);

private:
	static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);

	static inline bool finishedPlayingTTS = false;

	static void processMainThreadTasks();
	static inline std::queue<std::function<void()>> mainThreadTasks;
	static inline std::mutex taskMutex;
};