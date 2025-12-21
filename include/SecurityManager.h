#ifndef SECURITY_MANAGER_H
#define SECURITY_MANAGER_H

#include <string>

class SecurityManager {
public:
    static std::string hashPassword(const std::string& password);
    static std::string encryptMessage(const std::string& message); // Simple XOR/mock for now
    static std::string decryptMessage(const std::string& encrypted);
};

#endif // SECURITY_MANAGER_H
