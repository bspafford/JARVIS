#include "functionParser.h"

#include <iostream>
#include <string>
#include <regex>
#include <unordered_map>

ParsedCommand FunctionParser::parseFunctionCall(const std::string& input) {
    ParsedCommand result;

    // Match function name
    std::regex funcRegex(R"(^\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*\()");
    std::smatch funcMatch;
    if (std::regex_search(input, funcMatch, funcRegex)) {
        result.functionName = funcMatch[1];
    }

    // Match key-value pairs like key: "value"
    std::regex paramRegex(R"(([a-zA-Z_][a-zA-Z0-9_]*)\s*:\s*\"([^\"]*)\")");
    auto begin = std::sregex_iterator(input.begin(), input.end(), paramRegex);
    auto end = std::sregex_iterator();
    for (auto i = begin; i != end; ++i) {
        std::smatch match = *i;
        result.parameters[match[1]] = match[2];
    }

    return result;
}

ParsedCommand FunctionParser::parse(std::string command) {
    ParsedCommand cmd = parseFunctionCall(command);
    return cmd;
}