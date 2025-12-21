#ifndef CHAT_MANAGER_H
#define CHAT_MANAGER_H

#include <string>
#include <map>
#include <vector>
#include "UserManager.h"

struct Message {
    std::string sender;
    std::string content;
};

struct ChatHistory {
    std::string contactName;
    std::vector<Message> messages;
};

class ChatManager {
public:
    ChatManager();

    // Friend Management
    bool addFriend(const std::string& currentUser, const std::string& friendName, const UserManager& userMgr);
    void removeFriend(const std::string& currentUser, const std::string& friendName);
    const std::vector<std::string>& getFriendList(const std::string& currentUser);
    bool isFriend(const std::string& currentUser, const std::string& friendName);

    // Messaging
    void sendMessage(const std::string& sender, const std::string& receiver, const std::string& message);
    std::vector<Message> getMessages(const std::string& user1, const std::string& user2);

    // Helper to get all messages for a user (Inbox view)
    // In the original code, inbox showed everything mixed.
    // We will organize it better or keep it simple.
    // Let's keep a method to get specific chat history.

private:
    // Map: User -> List of Friends
    std::map<std::string, std::vector<std::string>> friends;

    // Map: Pair(User1, User2) -> List of Messages
    // We sort the pair string keys to ensure (A,B) and (B,A) point to same chat
    std::map<std::string, std::vector<Message>> chats;

    std::string getChatKey(const std::string& u1, const std::string& u2) const;
};

#endif // CHAT_MANAGER_H
