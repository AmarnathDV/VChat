#include "ChatManager.h"
#include "StorageManager.h"
#include "SecurityManager.h"
#include <algorithm>
#include <iostream>

ChatManager::ChatManager() {
    friends = StorageManager::loadFriends();
    chats = StorageManager::loadChats();
}

std::string ChatManager::getChatKey(const std::string& u1, const std::string& u2) const {
    if (u1 < u2) return u1 + "_" + u2;
    return u2 + "_" + u1;
}

bool ChatManager::addFriend(const std::string& currentUser, const std::string& friendName, const UserManager& userMgr) {
    if (currentUser == friendName) return false; // Can't add self
    if (!userMgr.userExists(friendName)) return false; // User must exist

    std::vector<std::string>& myFriends = friends[currentUser];
    // Check if already friend
    if (std::find(myFriends.begin(), myFriends.end(), friendName) != myFriends.end()) {
        return false; // Already friend
    }

    myFriends.push_back(friendName);
    StorageManager::saveFriends(friends);
    return true;
}

void ChatManager::removeFriend(const std::string& currentUser, const std::string& friendName) {
    std::vector<std::string>& myFriends = friends[currentUser];
    auto it = std::remove(myFriends.begin(), myFriends.end(), friendName);
    if (it != myFriends.end()) {
        myFriends.erase(it, myFriends.end());
        StorageManager::saveFriends(friends);
    }
}

const std::vector<std::string>& ChatManager::getFriendList(const std::string& currentUser) {
    return friends[currentUser];
}

bool ChatManager::isFriend(const std::string& currentUser, const std::string& friendName) {
    const auto& myFriends = friends[currentUser];
    return std::find(myFriends.begin(), myFriends.end(), friendName) != myFriends.end();
}

void ChatManager::sendMessage(const std::string& sender, const std::string& receiver, const std::string& message) {
    std::string key = getChatKey(sender, receiver);
    std::string encryptedMsg = SecurityManager::encryptMessage(message);
    chats[key].push_back({sender, encryptedMsg});
    StorageManager::saveChats(chats);
}

std::vector<Message> ChatManager::getMessages(const std::string& user1, const std::string& user2) {
    std::string key = getChatKey(user1, user2);
    const auto& encryptedMsgs = chats[key];

    std::vector<Message> decryptedMsgs;
    decryptedMsgs.reserve(encryptedMsgs.size());

    for (const auto& m : encryptedMsgs) {
        decryptedMsgs.push_back({m.sender, SecurityManager::decryptMessage(m.content)});
    }

    return decryptedMsgs;
}
