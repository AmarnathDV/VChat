#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <string>
#include <map>
#include <vector>
#include "ChatManager.h" // For Message struct
#include <nlohmann/json.hpp>

class StorageManager {
public:
    static void saveUsers(const std::map<std::string, std::string>& users);
    static std::map<std::string, std::string> loadUsers();

    static void saveChats(const std::map<std::string, std::vector<Message>>& chats);
    static std::map<std::string, std::vector<Message>> loadChats();

    static void saveFriends(const std::map<std::string, std::vector<std::string>>& friends);
    static std::map<std::string, std::vector<std::string>> loadFriends();
};

#endif // STORAGE_MANAGER_H
