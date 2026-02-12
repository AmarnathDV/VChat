#include "AIChatbot.h"
#include <algorithm>
#include <sstream>
#include <fstream>
#include <iostream>
#include <cctype>

AIChatbot::AIChatbot() : name("AI_Assistant") {
    loadRules();
}

std::string AIChatbot::getName() const {
    return name;
}

void AIChatbot::loadRules() {
    std::ifstream file("ai_responses.txt");
    if (!file.is_open()) {
        // Try fallback path if running from build/
        file.open("../ai_responses.txt");
    }

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            auto delimiterPos = line.find('|');
            if (delimiterPos == std::string::npos) continue;

            std::string keys = line.substr(0, delimiterPos);
            std::string response = line.substr(delimiterPos + 1);

            ResponseRule rule;
            rule.response = response;

            std::stringstream ss(keys);
            std::string key;
            while (std::getline(ss, key, ',')) {
                // Trim leading/trailing whitespace from key
                // (Though our file format is strict, it's safer)
                size_t first = key.find_first_not_of(" \t");
                if (first == std::string::npos) continue;
                size_t last = key.find_last_not_of(" \t");
                std::string trimmedKey = key.substr(first, (last - first + 1));

                rule.keywords.push_back(toLower(trimmedKey));
            }
            rules.push_back(rule);
        }
        file.close();
    }

    // Fallback rules if file loading failed or file was empty
    if (rules.empty()) {
         rules.push_back({{"hello", "hi", "hey"}, "Hello! I am your AI Assistant. (Fallback Mode)"});
         rules.push_back({{"bye", "goodbye"}, "Goodbye! Have a nice day."});
         rules.push_back({{"help"}, "I can help you with basic questions."});
         rules.push_back({{"joke"}, "Why did the developer go broke? Because he used up all his cache."});
         rules.push_back({{"weather"}, "I can't check the live weather yet."});
    }
}

std::string AIChatbot::toLower(const std::string& input) const {
    std::string processed = input;
    std::transform(processed.begin(), processed.end(), processed.begin(), ::tolower);
    return processed;
}

// Helper to check for whole word/phrase match
static bool containsPhrase(const std::string& input, const std::string& phrase) {
    if (phrase.empty()) return false;
    size_t pos = input.find(phrase);
    while (pos != std::string::npos) {
        bool boundaryBefore = (pos == 0) || !std::isalnum(static_cast<unsigned char>(input[pos - 1]));
        bool boundaryAfter = (pos + phrase.length() == input.length()) || !std::isalnum(static_cast<unsigned char>(input[pos + phrase.length()]));

        if (boundaryBefore && boundaryAfter) {
            return true;
        }
        pos = input.find(phrase, pos + 1);
    }
    return false;
}

std::string AIChatbot::getResponse(const std::string& input) {
    std::string processed = toLower(input);

    const ResponseRule* bestRule = nullptr;
    size_t maxScore = 0;

    for (const auto& rule : rules) {
        for (const auto& pattern : rule.keywords) {
            if (containsPhrase(processed, pattern)) {
                // Score is length of the matched pattern.
                // Longer specific phrases (e.g. "how are you") outweigh shorter ones (e.g. "how")
                if (pattern.length() > maxScore) {
                    maxScore = pattern.length();
                    bestRule = &rule;
                }
            }
        }
    }

    if (bestRule) {
        return bestRule->response;
    }

    return "That's interesting! Tell me more.";
}
