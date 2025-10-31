#include "functions.h"

#include <chrono>

functions::functions() {
	registry = {
		{"get_time", getTime },
		{"get_weather", getWeather }
	};
}

std::string functions::getTime() {
	std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
	std::time_t now_c = std::chrono::system_clock::to_time_t(now);
	std::tm* local_time = std::localtime(&now_c);
	std::string str(std::asctime(local_time));
	if (!str.empty() && str.back() == '\n') str.pop_back();
	return "It is currently " + str;
}

std::string functions::getWeather() {
	return "the weather is...";
}