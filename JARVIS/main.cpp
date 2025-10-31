#include "AudioParser.h"
#include "detectWakeWord.h"
#include "functions.h"
#include "AudioRecorder.h"
#include "TTS.h"

#include <iostream>

std::string commandToFunction(std::string command) {
	// simple method, change later to llm prediting closest
	if (command.find("time") != std::string::npos)
		return "get_time";
	else if (command.find("weather") != std::string::npos)
		return "get_weather";
}

int main() {
	TTS::playAudioFile("C:\\CPPLibraries\\piper\\temp_out.wav");
	return 0;
	functions::functions(); // initialize registry map

	std::vector<float> audioData = AudioRecorder::start();

	//std::string parsedAudio = AudioParser::parseAudio("C:/CPPLibraries/whisper.cpp/samples/jfk.wav");
	std::string parsedAudio = AudioParser::parseAudio(audioData);

	std::cout << "You: " << parsedAudio << "\n";

    std::string command = detectWakeWordCommand(parsedAudio);
	if (command.empty())
		return -1; // was no wake word

	std::string output = "";
	std::string funcName = commandToFunction(command);
	if (functions::registry.count(funcName))
		output = functions::registry[funcName]();
	else {
		output = "I am unable to do that yet sir";
	}

	TTS::textToSpeech(output);
	std::cout << "Jarvis: " << output << "\n";

	return 0;
}