#pragma once

#include <string>
#include <chrono>

class Stream {
public:
	static int streamAudio();

private:
	static inline std::string talkingLog;
	static inline bool isTalking = false;
	static inline std::chrono::steady_clock::time_point lastSpeechTime = std::chrono::steady_clock::now();
};