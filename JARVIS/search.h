#pragma once

#include <string>

class Search {
public:
	// Google Search JSON API
	static std::string searchQuery(std::string question);

private:
	static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp);
};