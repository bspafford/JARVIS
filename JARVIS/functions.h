#pragma once

#include <iostream>
#include <functional>

class functions {
public:
	functions();
	static std::string getTime();
	static std::string getWeather();

	static inline std::unordered_map<std::string, std::function<std::string()>> registry;
};