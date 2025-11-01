#include "main.h"
#include "AudioParser.h"
#include "detectWakeWord.h"
#include "functions.h"
#include "AudioRecorder.h"
#include "TTS.h"
#include "LLM.h"
#include "functionParser.h"

#include "stream.h"

#include <iostream>

int main(int argc, char* argv) {
	Main* _main = new Main();
	delete _main;
	return 0;
}

void Main::submitCommand(std::string parsedAudio) {
	std::string command = detectWakeWordCommand(parsedAudio);
	if (command.empty())
		return; // was no wake word

	std::string output = "";

	// now i need to parse the function
	// returns something like:
	//			  location,	   time
	// "get_time("\current\", \"now\")

	std::string unparsedFunction = LLM::generateCommand(command);
	ParsedCommand cmd = FunctionParser::parse(unparsedFunction);
	if (functions::registry.count(cmd.functionName))
		output = functions::registry[cmd.functionName](cmd);
	else {
		output = "I am unable to do that yet sir";
	}

	TTS::textToSpeech(output);
	std::cout << "Jarvis: " << output << "\n";
}

Main::Main() {
	functions::functions(); // initialize registry map
	LLM::init();

	Stream::streamAudio();
	
	//std::vector<float> audioData = AudioRecorder::start();

	//std::string parsedAudio = AudioParser::parseAudio("C:/CPPLibraries/whisper.cpp/samples/untitled.wav");
	//std::string parsedAudio = AudioParser::parseAudio(audioData);

	//std::cout << "You: " << parsedAudio << "\n";
}