#include "functions.h"
#include "LLM.h"

#include <chrono>


functions::functions() {
	registry = {
		// function name,		{ function ref,	parameters			user question,						what function should return as }
		{"get_time", registryData(getTime,		"location, time",	"what time is it in Japan?",		"get_time(location: \"Japan\", time: \"now\")")},
		{"get_weather", registryData(getWeather,"location, time",	"what's the weather?",				"get_weather(location: \"current\", time: \"now\")")},
		{"question", registryData(question,		"question",			"how tall is the average human",	"question(question: \"how tall is the average human\")")},
		{"play_music", registryData(playMusic,	"song",				"play some music",					"play_music(song: \"music\")")},
		{"stop_music", registryData(stopMusic,	"",					"stop the music",					"stop_music()")},
		{"tell_joke", registryData(tellJoke,	"joke",				"tell me a joke",					"tell_joke(joke: \"random\")") }
	};
}

std::string functions::getTime(ParsedCommand& cmd) {
	std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
	std::time_t now_c = std::chrono::system_clock::to_time_t(now);
	std::tm* local_time = std::localtime(&now_c);
	std::string str(std::asctime(local_time));
	if (!str.empty() && str.back() == '\n') str.pop_back();
	return LLM::generateResponse(cmd.functionName, str);
}

std::string functions::getWeather(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, "72 deg, New york city, sunny");
}

std::string functions::question(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, cmd.parameters["question"]);
}

std::string functions::playMusic(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, "Now playing" + cmd.parameters["song"]);
}

std::string functions::stopMusic(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, "Stopping the music sir");
}

std::string functions::tellJoke(ParsedCommand& cmd) {
	// problem with joks is that it generates joke with multiple lines, and I stop after reaching \n token cause otherwise i just get nonsense
	return "Sorry sir, but I dont currently have any jokes for you yet";
	//return LLM::generateResponse(cmd.functionName, cmd.parameters["joke"]);
}