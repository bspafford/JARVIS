#pragma once

#include <iostream>
#include <functional>
#include <unordered_map>

#include "functionParser.h"

class functions {
public:
	functions();
	static std::string getTime(ParsedCommand& parameters);
	static std::string getWeather(ParsedCommand& parameters);
	static std::string question(ParsedCommand& parameters);

	static inline std::unordered_map<std::string, std::function<std::string(ParsedCommand&)>> registry;
};