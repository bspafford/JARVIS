#include "search.h"
#include "secrets.h"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <curl/curl.h>

size_t Search::writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
	((std::string*)userp)->append((char*)contents, size * nmemb);
	return size * nmemb;
}

std::string Search::searchQuery(std::string query) {
	CURL* curl;
	CURLcode res;
	std::string readBuffer;


	curl = curl_easy_init();
	if (curl) {
		std::string url = "https://customsearch.googleapis.com/customsearch/v1?key=" + API_KEY + "&hl=en&q=" + std::string(curl_easy_escape(curl, query.c_str(), query.length()));

		curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

		// set a user agent
		curl_easy_setopt(curl, CURLOPT_USERAGENT, "libcurl-agent/1.0");

		// Perform the request
		res = curl_easy_perform(curl);

		if (res != CURLE_OK)
			std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << std::endl;

		curl_easy_cleanup(curl);
	}

	nlohmann::json data = nlohmann::json::parse(readBuffer);

	std::string summary = "";
	for (int i = 0; i < min(5, (int)data["items"].size()); ++i) { // only looks at top 5 links
		nlohmann::json item = data["items"][i];
		std::cout << "snippet: " << item["snippet"] << "\n";
		summary += item["snippet"].dump() + " ";
	}

	return summary;
}