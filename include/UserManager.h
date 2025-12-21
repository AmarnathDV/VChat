#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <string>
#include <map>
#include <vector>

class UserManager {
public:
    UserManager();
    bool signup(const std::string& username, const std::string& password);
    bool login(const std::string& username, const std::string& password);
    bool userExists(const std::string& username) const;
    void logout();
    std::string getCurrentUser() const;
    const std::map<std::string, std::string>& getAllUsers() const;

private:
    std::map<std::string, std::string> users; // username -> password
    std::string currentUser;
};

#endif // USER_MANAGER_H
