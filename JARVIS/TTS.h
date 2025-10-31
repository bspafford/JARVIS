#pragma once

#include <string>
#include "miniaudio.h"

class TTS {
public:
	// returns the path
	static void textToSpeech(std::string text);
	static void playAudioFile(std::string path);
};