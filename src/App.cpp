#include "App.h"
#include <iostream>
#include <limits>
#include <cstdlib>

// ANSI Colors
const std::string RESET = "\033[0m";
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string BLUE = "\033[34m";
const std::string MAGENTA = "\033[35m";
const std::string CYAN = "\033[36m";

void clearScreen() {
    // Portable-ish way to clear screen
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[1;1H";
#endif
}

// Helper to clear input buffer
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printHeader() {
    clearScreen();
    std::cout << CYAN;
    std::cout << "========================================\n";
    std::cout << "      V-CHAT: Next Gen Messenger        \n";
    std::cout << "========================================\n";
    std::cout << RESET;
}

void App::run() {
    // Register the AI Assistant as a system user (password is internal/irrelevant)
    if (!userMgr.userExists(aiBot.getName())) {
        userMgr.signup(aiBot.getName(), "system_ai_password");
    }

    printHeader();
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
    std::cout << "\n" << YELLOW << "1. Sign Up\n";
    std::cout << "2. Sign In\n";
    std::cout << "3. Exit" << RESET << "\n\n";
    std::cout << "Enter choice: ";

    if (!(std::cin >> choice)) {
        clearInput();
        return;
    }

    switch (choice) {
        case 1: handleSignup(); break;
        case 2: handleLogin(); break;
        case 3: exit(0);
        default: std::cout << RED << "Invalid choice." << RESET << std::endl;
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
    std::cout << "\nUsername: ";
    std::cin >> username;
    std::cout << "Password: ";
    std::cin >> pwd;

    if (userMgr.login(username, pwd)) {
        std::cout << GREEN << "\nLogin successful! Welcome " << username << ".\n" << RESET;
        printHeader();
    } else {
        std::cout << RED << "\nLogin failed. Please try again.\n" << RESET;
    }
}

void App::showUserMenu() {
    std::string uname = userMgr.getCurrentUser();
    int choice;

    std::cout << "\nLogged in as: " << GREEN << uname << RESET << "\n";
    std::cout << BLUE << "----------------------------------------" << RESET << "\n";
    std::cout << "1. Inbox\n";
    std::cout << "2. Chat\n";
    std::cout << "3. Friend List\n";
    std::cout << "4. Add Friend\n";
    std::cout << "5. Remove Friend\n";
    std::cout << "6. Group Chat\n";
    std::cout << "7. Log Out\n";
    std::cout << BLUE << "----------------------------------------" << RESET << "\n";
    std::cout << "Enter choice: ";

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
