#include "LLM.h"
#include "functions.h"

#include <iostream>
#include <vector>

// load the model
void LLM::init() {
	const char* modelPath = "C:/Users/bspaf/Downloads/huggingface/Mistral-7B-v0.1-GGUF/mistral-7b-v0.1.Q4_K_M.gguf";

	llama_model_params params = llama_model_default_params();
	params.main_gpu = 0;
	params.n_gpu_layers = 40;

	model = llama_model_load_from_file(modelPath, params);
	if (!model) {
		std::cout << "model was not loaded successfully\n";
		return;
	}

	llama_context_params cparams = llama_context_default_params();
	ctx = llama_init_from_model(model, cparams);

	// convert prompt to tokens
	vocab = llama_model_get_vocab(model);
	tokens = new llama_token[n_tokens];

	// create a sampler chain
	llama_sampler_chain_params sparams = llama_sampler_chain_default_params();
	smpl = llama_sampler_chain_init(sparams);

	// add sampling strategies (temp + top_p + greedy for example)
	llama_sampler_chain_add(smpl, llama_sampler_init_temp(0.8f));
	llama_sampler_chain_add(smpl, llama_sampler_init_top_p(0.9f, 1));
	llama_sampler_chain_add(smpl, llama_sampler_init_greedy());

	makeFunctionString();
}

// generate command response
std::string LLM::generateCommand(std::string prompt) {
	if (!ctx) {
		std::cout << "LLM was not initialized\n";
		return "";
	}

	clearCache();

	//std::string systemPrompt = "You are a helpful assistant that maps user questions to functions."
	//	"\nYou can only respond with one function name from this list:"
	//	"\n" + functionString +
	//	//"\nget_weather, get_time, play_music, stop_music, tell_joke, get_news"
	//	/*"\nExamples:"
	//	"\nUser: what's the weather today?"
	//	"\nFunction: get_weather"
	//	"\nUser: can you tell me the time?"
	//	"\nFunction: get_time"
	//	"\nUser: I want to hear a joke"
	//	"\nFunction: tell_joke"
	//	"\nUser: play something upbeat"
	//	"\nFunction: play_music"*/
	//	"\nNow respond with only the function name.No extra words."
	//	"\nUser: " + prompt + " Function: ";

	/*std::string systemPrompt = "You are a helpful assistant that maps user questions to functions.\n"
		"You can only respond with one function from this list, optionally including parameters in JSON-like syntax:\n"
		"get_weather(location, time), get_time(location, time), play_music(song), stop_music(), tell_joke(), get_news(topic)\n\n"
		"Examples:\n"
		"User: what's the weather?\n"
		"Function: get_weather(location: \"current\", time: \"now\")\n"
		"User: what time is it?\n"
		"Function: get_time(location: \"current\", time: \"now\")\n"
		"User: play my favorite song\n"
		"Function: play_music(song: \"my favorite song\")\n"
		"User: tell me a joke\n"
		"Function: tell_joke()\n\n"
		"Now respond with only the function call. No extra words.\n"
		"User: " + prompt + "\nFunction:";*/

	std::string systemPrompt = "You are a helpful assistant that converts user questions into function calls.\n"
		"You must always respond with exactly ONE function call from this list:\n"
		"get_weather(location, time), get_time(location, time), play_music(song), stop_music(), tell_joke(), get_news(topic)\n\n"
		"Rules:\n"
		"- 'location' refers to a physical place like 'New York', 'London', or 'current'.\n"
		"- 'time' refers to when something happens, like 'now', 'today', 'tomorrow', or 'next Tuesday'.\n"
		"- If the user does not specify one of the parameters, fill it with a sensible default such as 'current' or 'now'.\n"
		"- Do NOT swap parameters or guess meanings beyond these definitions.\n"
		"- Respond ONLY with the function call, no extra text.\n"
		"- Or if none of the functions match, answer with 'question' with the user question as the parameter\n\n"
		"Examples:\n"
		"User: how tall is the average human\n"
		"Function: question(question: \"how tall is the average human\")\n"
		"User: what's the weather?\n"
		"Function: get_weather(location: \"current\", time: \"now\")\n"
		"User: what's the weather in Paris tomorrow?\n"
		"Function: get_weather(location: \"Paris\", time: \"tomorrow\")\n"
		"User: what time is it in Japan?\n"
		"Function: get_time(location: \"Japan\", time: \"now\")\n"
		"User: play some jazz music\n"
		"Function: play_music(song: \"jazz\")\n"
		"User: stop the music\n"
		"Function: stop_music()\n"
		"User: tell me a joke\n"
		"Function: tell_joke()\n\n"
		"Now respond with only the function call. No extra words.\n"
		"User: " + prompt + "\nFunction:";

	std::string command = generate(systemPrompt);
	std::cout << "Command: " << command << "\n";
	return command;
}

std::string LLM::generateResponse(std::string functionName, std::string data) {
	if (!ctx) {
		std::cout << "LLM was not initialized\n";
		return "";
	}

	clearCache();

	std::string systemPrompt =
		"You are a friendly voice assistant. Respond naturally to user commands. "
		"Use the live data provided below.\n";

	std::string prompt = systemPrompt +
		"function name: " + functionName + "\n" +
		"Live Data: " + data + "\n" +
		"Assistant:";

	std::string response = generate(prompt);
	std::cout << "Jarvis response: " << response << "\n";
	return response;
}

std::string LLM::generate(std::string prompt) {
	tokenNum = llama_tokenize(vocab, prompt.c_str(), prompt.size(), tokens, n_tokens, false, false);
	batch = llama_batch_init(tokenNum, 0, 1);
	for (int i = 0; i < tokenNum; ++i) {
		//std::cout << "tokens: " << tokens[i];
		batch.token[i] = tokens[i];
		batch.pos[i] = i; // position in sequence
		batch.n_seq_id[i] = 1; // how many sequence IDs this token belongs to
		batch.seq_id[i] = new llama_seq_id[i]{ 0 }; // assign it to sequence 0
		batch.logits[i] = (i == tokenNum - 1); // only get logits for last token
	}
	batch.n_tokens = tokenNum;

	if (int32_t error = llama_decode(ctx, batch) != 0) {
		std::cout << (error < 0 ? "Error" : "Warning") << " decoding: " << error << "\n";
		if (error < 0)
			return "";
	}

	std::vector<llama_token> output;
	for (int i = 0; i < 50; ++i) { // generate 50 tokens
		llama_token new_tok = llama_sampler_sample(smpl, ctx, -1);
		if (llama_vocab_is_eog(vocab, new_tok) || new_tok == 13) // if eng of generation or token is '\n'
			break;
		output.push_back(new_tok);

		// feed the sampled token back into the model
		llama_batch one = llama_batch_get_one(&new_tok, 1);
		llama_decode(ctx, one);
	}

	char buffer[4096];
	int32_t written = llama_detokenize(vocab, output.data(), output.size(), buffer, sizeof(buffer), false, false);
	if (written < 0) {
		std::cout << "Error llama_detokenize: " << written << "\n";
		return "";
	}

	return std::string(buffer, written);
}

void LLM::clearCache() {
	llama_memory_t memory = llama_get_memory(ctx);
	llama_memory_seq_rm(memory, 0, -1, -1);
}

void LLM::makeFunctionString() {
	functionString = "";
	// get_weather, get_time, play_music, stop_music, tell_joke, get_news
	for (const auto& functionName : functions::registry) {
		functionString += functionName.first + ", ";
	}
	functionString.erase(functionString.length() - 2); // removes ", "
}