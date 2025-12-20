#include "AIChatbot.h"
#include <algorithm>
#include <sstream>

AIChatbot::AIChatbot() : name("AI_Assistant") {}

std::string AIChatbot::getName() const {
    return name;
}

// Simple rule-based mock for now
std::string AIChatbot::getResponse(const std::string& input) {
    std::string processed = input;
    std::transform(processed.begin(), processed.end(), processed.begin(), ::tolower);

    if (processed.find("hello") != std::string::npos || processed.find("hi") != std::string::npos) {
        return "Hello! I am your AI Assistant. How can I help you today?";
    }
    if (processed.find("how are you") != std::string::npos) {
        return "I'm just a computer program, but I'm functioning perfectly! How about you?";
    }
    if (processed.find("weather") != std::string::npos) {
        return "I can't check the live weather yet, but it's always sunny in the digital world!";
    }
    if (processed.find("help") != std::string::npos) {
        return "I can chat with you, tell you jokes, or help you navigate this app.";
    }
    if (processed.find("joke") != std::string::npos) {
        return "Why do programmers prefer dark mode? Because light attracts bugs!";
    }
    if (processed.find("bye") != std::string::npos) {
        return "Goodbye! Have a great day!";
    }

    return "That's interesting! Tell me more. (Note: Real AI API integration coming soon!)";
}
