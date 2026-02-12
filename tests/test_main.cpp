#include <iostream>
#include <cassert>
#include "../include/UserManager.h"
#include "../include/ChatManager.h"
#include "../include/AIChatbot.h"

void testUserManager() {
    UserManager um;
    assert(um.signup("alice", "password123"));
    assert(!um.signup("alice", "password456")); // Duplicate
    assert(um.login("alice", "password123"));
    assert(!um.login("alice", "wrongpass"));
    assert(um.getCurrentUser() == "alice");
    um.logout();
    assert(um.getCurrentUser().empty());
    std::cout << "UserManager tests passed.\n";
}

void testChatManager() {
    UserManager um;
    um.signup("alice", "123");
    um.signup("bob", "123");

    ChatManager cm;
    // Test Add Friend
    assert(cm.addFriend("alice", "bob", um));
    assert(!cm.addFriend("alice", "charlie", um)); // Charlie doesn't exist
    assert(cm.isFriend("alice", "bob"));

    // Test Messages
    cm.sendMessage("alice", "bob", "Hello Bob");
    auto msgs = cm.getMessages("alice", "bob");
    assert(msgs.size() == 1);
    assert(msgs[0].sender == "alice");
    assert(msgs[0].content == "Hello Bob");

    std::cout << "ChatManager tests passed.\n";
}

void testAIChatbot() {
    AIChatbot bot;
    assert(bot.getName() == "AI_Assistant");

    // Test basic greeting
    std::string response = bot.getResponse("Hello there");
    assert(response.find("Hello") != std::string::npos);

    // Test specific knowledge
    response = bot.getResponse("Tell me a joke");
    assert(response.find("bugs") != std::string::npos);

    // Test phrase matching
    // "how are you" matches "how are you" rule
    response = bot.getResponse("HOW are YOU doing?");
    assert(response.find("functioning") != std::string::npos);

    // Test differentiation between similar phrases
    response = bot.getResponse("Who are you?");
    assert(response.find("VChat AI") != std::string::npos);

    // Test fallback
    response = bot.getResponse("sdlfkjsdflkj");
    // Should be the default "Tell me more" or similar
    assert(response.find("Tell me more") != std::string::npos);

    // Test word boundary (should NOT match "hi" in "this")
    // "hi" is a keyword. "this" contains "hi".
    response = bot.getResponse("this is a test");
    // "this" should not trigger "hi" response.
    // If it doesn't match anything, it returns fallback "Tell me more".
    // "hi" response is "Hello!..."
    assert(response.find("Hello") == std::string::npos);

    std::cout << "AIChatbot tests passed.\n";
}

int main() {
    testUserManager();
    testChatManager();
    testAIChatbot();
    std::cout << "All tests passed!\n";
    return 0;
}
