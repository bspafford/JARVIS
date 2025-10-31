#include "AudioParser.h"
#include "detectWakeWord.h"
#include "functions.h"
#include "AudioRecorder.h"
#include "TTS.h"
#include "LLM.h"

#include <iostream>

int main() {
	functions::functions(); // initialize registry map
	LLM::init();

	std::vector<float> audioData = AudioRecorder::start();

	//std::string parsedAudio = AudioParser::parseAudio("C:/CPPLibraries/whisper.cpp/samples/jfk.wav");
	std::string parsedAudio = AudioParser::parseAudio(audioData);

	std::cout << "You: " << parsedAudio << "\n";

    std::string command = detectWakeWordCommand(parsedAudio);
	if (command.empty())
		return -1; // was no wake word

	std::string output = "";
	std::string funcName = LLM::generateCommand(command);
	if (functions::registry.count(funcName))
		output = functions::registry[funcName]();
	else {
		output = "I am unable to do that yet sir";
	}

	TTS::textToSpeech(output);
	std::cout << "Jarvis: " << output << "\n";

	return 0;
}