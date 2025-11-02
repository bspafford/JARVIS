#pragma once

#include <iostream>
#include <functional>
#include <unordered_map>

#include "functionParser.h"

struct registryData {
	std::function<std::string(ParsedCommand&)> function;
	// location, time
	std::string params;
	// "what time is it?"
	std::string input;
	// "get_time(location: \"current\", time: \"now\")"
	std::string output;

	registryData(std::function<std::string(ParsedCommand&)> _function, std::string _params, std::string _input, std::string _output) : function(_function), params(_params), input(_input), output(_output) {};
	registryData() {};
};

class functions {
public:
	functions();
	static std::string getTime(ParsedCommand& parameters);
	static std::string getDate(ParsedCommand& cmd);
	static std::string getWeather(ParsedCommand& parameters);
	static std::string question(ParsedCommand& parameters);
	static std::string playMusic(ParsedCommand& parameters);
	static std::string stopMusic(ParsedCommand& parameters);
	static std::string tellJoke(ParsedCommand& parameters);
	static std::string openApp(ParsedCommand& parameters);

	static inline std::unordered_map<std::string, registryData> registry;
};