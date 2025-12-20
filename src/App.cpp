#include "App.h"
#include <iostream>
#include <limits>

// Helper to clear input buffer
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void App::run() {
    // Register the AI Assistant as a system user (password is internal/irrelevant)
    if (!userMgr.userExists(aiBot.getName())) {
        userMgr.signup(aiBot.getName(), "system_ai_password");
    }

    std::cout << "\n\t\t\tWELCOME TO THE V-MESSENGER\n";
    while (true) {
        if (userMgr.getCurrentUser().empty()) {
            showMainMenu();
        } else {
            showUserMenu();
        }
    }
}

void App::showMainMenu() {
    int choice;
    std::cout << "\nPlease Enter your choice\n  1-Sign_up\n  2-Sign_in\n  3-Exit \n \n" << std::endl;
    if (!(std::cin >> choice)) {
        clearInput();
        return;
    }

    switch (choice) {
        case 1: handleSignup(); break;
        case 2: handleLogin(); break;
        case 3: exit(0);
        default: std::cout << "Invalid choice." << std::endl;
    }
}

void App::handleSignup() {
    std::string username, pwd;
    std::cout << "\nchoose a username\n";
    std::cin >> username;
    std::cout << "\nchoose a password\n";
    std::cin >> pwd;

    if (userMgr.signup(username, pwd)) {
        std::cout << "\nSign up successful! You can now log in.\n";
    } else {
        std::cout << "\nSorry! username not available..please try with some other name\n";
    }
}

void App::handleLogin() {
    std::string username, pwd;
    std::cout << "\nenter your username\n";
    std::cin >> username;
    std::cout << "\nenter your password\n";
    std::cin >> pwd;

    if (userMgr.login(username, pwd)) {
        std::cout << "\nWELCOME " << username << "!!  You have successfully logged in \n";
    } else {
        std::cout << "\nusername or password incorrect\n\t!!Please try again\n";
    }
}

void App::showUserMenu() {
    std::string uname = userMgr.getCurrentUser();
    int choice;

    std::cout << "\n\n\t\t\t     WELCOME    " << uname << "\n\n";
    std::cout << "\n\t    ***********Choose from following menu**********\n";
    std::cout << "\n1-Inbox\n2-Chat\n3-Friend_list\n4-Add friend\n5-Unfriend\n6-Group chat\n7-Log out\n";

    if (!(std::cin >> choice)) {
        clearInput();
        return;
    }

    switch (choice) {
        case 1: handleInbox(); break;
        case 2: handleChat(); break;
        case 3: handleFriendList(); break;
        case 4: handleAddFriend(); break;
        case 5: handleUnfriend(); break;
        case 6: handleGroupChat(); break;
        case 7:
            userMgr.logout();
            std::cout << "\nyou have been successfully logged out\n";
            break;
        default: std::cout << "Invalid choice." << std::endl;
    }
}

void App::handleInbox() {
    // In original code, inbox showed everything. Here we can iterate friends and show messages?
    // Or just show messages from all chats?
    // Let's iterate over friends for now, or just implement a simple "Check messages from X"
    // To mimic original behavior "All Messages in your Inbox":
    // We need to find all chats involving this user.
    // For simplicity in this refactor, I'll ask which user to view messages from,
    // OR we can improve it to show *all* received messages.
    // The original logic `sms[uname].mess` stored strings formatted as "Sender: Message".
    // I'll stick to a cleaner approach: select a contact to view history.

    std::string contact;
    std::cout << "\nEnter username to view chat history with: ";
    std::cin >> contact;

    if (!userMgr.userExists(contact)) {
         std::cout << "\nUser not found.\n";
         return;
    }

    auto msgs = chatMgr.getMessages(userMgr.getCurrentUser(), contact);
    if (msgs.empty()) {
        std::cout << "\nNo messages yet.\n";
    } else {
        std::cout << "\n--- Chat with " << contact << " ---\n";
        for (const auto& m : msgs) {
            std::cout << m.sender << ": " << m.content << std::endl;
        }
    }

    // Pause
    std::cout << "\nPress any key and enter to continue...";
    std::string dummy; std::cin >> dummy;
}

void App::handleChat() {
    std::string recipient;
    std::cout << "\nPlease enter the recipient's name (or '" << aiBot.getName() << "' for AI):\n";
    std::cin >> recipient;

    if (!userMgr.userExists(recipient)) {
        std::cout << "\nSorry!! No user found\n";
        return;
    }

    std::string msg;
    std::cout << "\nPlease Type Your message :\n";

    // Better input clearing
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, msg);

    chatMgr.sendMessage(userMgr.getCurrentUser(), recipient, msg);
    std::cout << "\nYour message has been sent\n";

    // If talking to AI, generate immediate response
    if (recipient == aiBot.getName()) {
        std::cout << "\n(AI is typing...)\n";
        std::string response = aiBot.getResponse(msg);
        chatMgr.sendMessage(aiBot.getName(), userMgr.getCurrentUser(), response);
        std::cout << "AI: " << response << "\n";
    }
}

void App::handleFriendList() {
    auto friends = chatMgr.getFriendList(userMgr.getCurrentUser());
    std::cout << "\nWelcome " << userMgr.getCurrentUser() << " Your Friends are:\n";
    for (const auto& f : friends) {
        std::cout << "\n" << f;
    }
    std::cout << "\n\nTotal friends: " << friends.size() << "\n";

    std::cout << "\nPress any key and enter to continue...";
    std::string dummy; std::cin >> dummy;
}

void App::handleAddFriend() {
    std::string addname;
    std::cout << "\nEnter the name which you want to add in your friend list\n";
    std::cin >> addname;

    std::cout << "\nPlease wait! checking for " << addname << "......\n";
    // Removed busy wait loop

    if (chatMgr.addFriend(userMgr.getCurrentUser(), addname, userMgr)) {
         std::cout << "\nCongratulations! " << addname << " has been added to your friend list\n";
    } else {
        // Could be self, not exist, or already friend.
        if (addname == userMgr.getCurrentUser()) {
             std::cout << "\nSorry! Can't add yourself to your friend list\n";
        } else if (!userMgr.userExists(addname)) {
             std::cout << "\nSorry!! this username does not exist\n";
        } else {
             std::cout << "\n" << addname << " already exists in your friend list\n";
        }
    }
}

void App::handleUnfriend() {
    std::string name;
    std::cout << "\nenter the friend name you want to unfriend \n";
    std::cin >> name;

    if (chatMgr.isFriend(userMgr.getCurrentUser(), name)) {
        chatMgr.removeFriend(userMgr.getCurrentUser(), name);
        std::cout << name << " has been successfully removed from your friend list\n";
    } else {
        std::cout << "\nNo such friend exists in your friend list\n";
    }
}

void App::handleGroupChat() {
    std::vector<std::string> recipients;
    while (true) {
        std::string recipient;
        std::cout << "Enter recipient: ";
        std::cin >> recipient;

        if (userMgr.userExists(recipient)) {
            recipients.push_back(recipient);
        } else {
            std::cout << "\nSorry!! No such user exist\n";
        }

        char ch;
        std::cout << "Do you want to add more recipients (y/n)?\n";
        std::cin >> ch;
        if (ch == 'n' || ch == 'N') break;
    }

    if (recipients.empty()) return;

    std::string msg;
    std::cout << "\nPlease Type Your message :\n";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, msg);

    for (const auto& rec : recipients) {
        chatMgr.sendMessage(userMgr.getCurrentUser(), rec, msg);
    }
    std::cout << "\nYour message has been sent\n";
}
