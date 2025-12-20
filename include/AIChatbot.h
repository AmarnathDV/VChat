#ifndef AI_CHATBOT_H
#define AI_CHATBOT_H

#include <string>

class AIChatbot {
public:
    AIChatbot();
    std::string getResponse(const std::string& input);
    std::string getName() const;

private:
    std::string name;
    // In a real implementation, we would store API keys or model paths here.
};

#endif // AI_CHATBOT_H
