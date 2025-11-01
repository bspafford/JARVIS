#pragma once

#include <string>
#include <unordered_map>

struct ParsedCommand {
	std::string functionName;
	std::unordered_map<std::string, std::string> parameters;
};

class FunctionParser {
public:
	// returns Parsed commands
	// std::string: called command
	// unordered_map: parameter name, then parameter value
	//	location: current
	//	time: tomorrow
	static ParsedCommand parse(std::string command);
	static ParsedCommand parseFunctionCall(const std::string& input);
};