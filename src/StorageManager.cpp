#include "StorageManager.h"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

const std::string USERS_FILE = "users.json";
const std::string CHATS_FILE = "chats.json";
const std::string FRIENDS_FILE = "friends.json";

void StorageManager::saveUsers(const std::map<std::string, std::string>& users) {
    json j(users);
    std::ofstream file(USERS_FILE);
    if (file.is_open()) {
        file << j.dump(4);
    }
}

std::map<std::string, std::string> StorageManager::loadUsers() {
    std::map<std::string, std::string> users;
    std::ifstream file(USERS_FILE);
    if (file.is_open()) {
        json j;
        file >> j;
        users = j.get<std::map<std::string, std::string>>();
    }
    return users;
}

void StorageManager::saveChats(const std::map<std::string, std::vector<Message>>& chats) {
    // Convert custom struct to json
    json j_chats;
    for (const auto& [key, msgs] : chats) {
        json j_msgs = json::array();
        for (const auto& m : msgs) {
            j_msgs.push_back({{"sender", m.sender}, {"content", m.content}});
        }
        j_chats[key] = j_msgs;
    }

    std::ofstream file(CHATS_FILE);
    if (file.is_open()) {
        file << j_chats.dump(4);
    }
}

std::map<std::string, std::vector<Message>> StorageManager::loadChats() {
    std::map<std::string, std::vector<Message>> chats;
    std::ifstream file(CHATS_FILE);
    if (file.is_open()) {
        json j_chats;
        file >> j_chats;
        for (auto& [key, val] : j_chats.items()) {
            std::vector<Message> msgs;
            for (auto& m : val) {
                msgs.push_back({m["sender"], m["content"]});
            }
            chats[key] = msgs;
        }
    }
    return chats;
}

void StorageManager::saveFriends(const std::map<std::string, std::vector<std::string>>& friends) {
    json j(friends);
    std::ofstream file(FRIENDS_FILE);
    if (file.is_open()) {
        file << j.dump(4);
    }
}

std::map<std::string, std::vector<std::string>> StorageManager::loadFriends() {
    std::map<std::string, std::vector<std::string>> friends;
    std::ifstream file(FRIENDS_FILE);
    if (file.is_open()) {
        json j;
        file >> j;
        friends = j.get<std::map<std::string, std::vector<std::string>>>();
    }
    return friends;
}
