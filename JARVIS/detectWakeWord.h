#pragma once

#include <string>
#include <algorithm>
#include <vector>
#include <sstream>
#include <cctype>

// --- Utility: lowercase + remove punctuation ---
std::string normalize(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (std::isalpha(c) || std::isspace(c))
            out += std::tolower(c);
    }
    return out;
}

// --- Levenshtein distance ---
int levenshtein(const std::string& s1, const std::string& s2) {
    const size_t m = s1.size();
    const size_t n = s2.size();
    std::vector<int> prev(n + 1), curr(n + 1);

    for (size_t j = 0; j <= n; ++j)
        prev[j] = j;

    for (size_t i = 1; i <= m; ++i) {
        curr[0] = i;
        for (size_t j = 1; j <= n; ++j) {
            int cost = (tolower(s1[i - 1]) == tolower(s2[j - 1])) ? 0 : 1;
            curr[j] = std::min({
                curr[j - 1] + 1,
                prev[j] + 1,
                prev[j - 1] + cost
                });
        }
        prev = curr;
    }
    return curr[n];
}

// --- Similarity (0–1) ---
double wordSimilarity(const std::string& a, const std::string& b) {
    int dist = levenshtein(a, b);
    return 1.0 - (double)dist / std::max(a.size(), b.size());
}

// --- Detect wake word and extract command ---
std::string detectWakeWordCommand(const std::string& input) {
    std::string text = normalize(input);

    std::vector<std::string> wakeWords = {
        "jarvis", "hey jarvis"
    };

    // Split into words
    std::istringstream iss(text);
    std::vector<std::string> words;
    std::string word;
    while (iss >> word)
        words.push_back(word);

    // Try matching 1–3 word windows
    for (size_t i = 0; i < std::min<size_t>(3, words.size()); ++i) {
        for (size_t len = 1; len <= 2 && i + len <= words.size(); ++len) {
            std::string phrase;
            for (size_t j = i; j < i + len; ++j) {
                if (j > i) phrase += " ";
                phrase += words[j];
            }

            for (const auto& wake : wakeWords) {
                if (wordSimilarity(phrase, wake) > 0.8) {
                    // Return remainder of text
                    std::ostringstream rest;
                    for (size_t k = i + len; k < words.size(); ++k) {
                        if (k > i + len) rest << " ";
                        rest << words[k];
                    }
                    return rest.str();
                }
            }
        }
    }
    return ""; // no wake word detected
}