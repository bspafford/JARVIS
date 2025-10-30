#include "AudioParser.h"
#include "detectWakeWord.h"
#include "functions.h"
#include "AudioRecorder.h"

#include <string>

std::string commandToFunction(std::string command) {
	// simple method, change later to llm prediting closest
	if (command.find("time") != std::string::npos)
		return "get_time";
	else if (command.find("weather") != std::string::npos)
		return "get_weather";
}

int main() {
	functions::functions(); // initialize registry map

	std::vector<float> audioData = AudioRecorder::start();

	//std::string parsedAudio = AudioParser::parseAudio("C:/CPPLibraries/whisper.cpp/samples/jfk.wav");
	std::string parsedAudio = AudioParser::parseAudio(audioData);

	std::cout << "You: " << parsedAudio << "\n";

    std::string command = detectWakeWordCommand(parsedAudio);
	if (command.empty())
		return -1; // was no wake word

	std::string funcName = commandToFunction(command);
	if (functions::registry.count(funcName))
		std::cout << functions::registry[funcName]() << "\n";
	else {
		std::cout << "Jarvis: I am unable to do that yet sir\n";
	}

	return 0;
}