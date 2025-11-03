#pragma once

#include <string>

#include "llama.h"

class LLM {
public:
	static void init();
	// used to generate a command like get_weather, get_time, play_music, etc
	static std::string generateCommand(std::string prompt);
	// used to generate a prompt like "The current time is 7:00 a.m."
	static std::string generateResponse(std::string functionName, std::string data, bool useSearch = false);

private:
	static std::string generate(std::string prompt);
	static void clearCache();
	// create a string for the system prompt for generateCommand
	// example: get_weather, get_time, play_music, stop_music, tell_joke, get_news
	static void makeFunctionStrings();

	static inline std::string functionList;
	static inline std::string functionString;
	static inline std::string exampleString;

	static inline int32_t n_tokens = 2056;
	static inline int32_t embd = 32;
	static inline int32_t n_seq_max = 10;

	static inline llama_context* ctx;
	static inline llama_model* model;
	static inline const llama_vocab* vocab;
	static inline llama_token* tokens;
	static inline int32_t tokenNum;
	static inline llama_sampler* smpl;
	static inline llama_batch batch;
};