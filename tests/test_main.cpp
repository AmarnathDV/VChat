#include <iostream>
#include <cassert>
#include <cstdio>
#include "../include/UserManager.h"
#include "../include/ChatManager.h"
#include "../include/AIChatbot.h"

void clearData() {
    std::remove("users.json");
    std::remove("chats.json");
    std::remove("friends.json");
}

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

    std::string response = bot.getResponse("Hello there");
    assert(response.find("Hello") != std::string::npos);

    response = bot.getResponse("Tell me a joke");
    assert(response.find("bugs") != std::string::npos);

    std::cout << "AIChatbot tests passed.\n";
}

int main() {
    clearData(); // Start fresh
    testUserManager();
    testChatManager();
    testAIChatbot();
    clearData(); // Clean up
    std::cout << "All tests passed!\n";
    return 0;
}
