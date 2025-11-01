#include "functions.h"
#include "LLM.h"

#include <chrono>


functions::functions() {
	registry = {
		{"get_time", getTime },
		{"get_weather", getWeather },
		{"question", question }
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