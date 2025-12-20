#ifndef APP_H
#define APP_H

#include "UserManager.h"
#include "ChatManager.h"
#include "AIChatbot.h"

class App {
public:
    void run();

private:
    UserManager userMgr;
    ChatManager chatMgr;
    AIChatbot aiBot;

    void showMainMenu();
    void showUserMenu();

    // Menu Actions
    void handleSignup();
    void handleLogin();
    void handleInbox();
    void handleChat();
    void handleFriendList();
    void handleAddFriend();
    void handleUnfriend();
    void handleGroupChat();
};

#endif // APP_H
