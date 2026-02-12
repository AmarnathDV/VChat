#ifndef AI_CHATBOT_H
#define AI_CHATBOT_H

#include <string>
#include <vector>

class AIChatbot {
public:
    AIChatbot();
    std::string getResponse(const std::string& input);
    std::string getName() const;

private:
    struct ResponseRule {
        std::vector<std::string> keywords;
        std::string response;
    };

    std::string name;
    std::vector<ResponseRule> rules;

    void loadRules();
    std::string toLower(const std::string& input) const;
};

#endif // AI_CHATBOT_H
