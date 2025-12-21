#include "UserManager.h"
#include "SecurityManager.h"
#include "StorageManager.h"
#include <iostream>

UserManager::UserManager() {
    users = StorageManager::loadUsers();
}

bool UserManager::signup(const std::string& username, const std::string& password) {
    if (users.find(username) != users.end()) {
        return false; // User already exists
    }
    std::string hashedPassword = SecurityManager::hashPassword(password);
    users[username] = hashedPassword;
    StorageManager::saveUsers(users);
    return true;
}

bool UserManager::login(const std::string& username, const std::string& password) {
    auto it = users.find(username);
    std::string hashedPassword = SecurityManager::hashPassword(password);
    if (it != users.end() && it->second == hashedPassword) {
        currentUser = username;
        return true;
    }
    return false;
}

bool UserManager::userExists(const std::string& username) const {
    return users.find(username) != users.end();
}

void UserManager::logout() {
    currentUser.clear();
}

std::string UserManager::getCurrentUser() const {
    return currentUser;
}

const std::map<std::string, std::string>& UserManager::getAllUsers() const {
    return users;
}
