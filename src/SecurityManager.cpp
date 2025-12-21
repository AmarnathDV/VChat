#include "SecurityManager.h"
#include <openssl/evp.h>
#include <sstream>
#include <iomanip>
#include <vector>

std::string SecurityManager::hashPassword(const std::string& password) {
    EVP_MD_CTX* context = EVP_MD_CTX_new();
    const EVP_MD* md = EVP_sha256();
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int lengthOfHash = 0;

    EVP_DigestInit_ex(context, md, nullptr);
    EVP_DigestUpdate(context, password.c_str(), password.size());
    EVP_DigestFinal_ex(context, hash, &lengthOfHash);
    EVP_MD_CTX_free(context);

    std::stringstream ss;
    for (unsigned int i = 0; i < lengthOfHash; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}

// Simple XOR encryption for demonstration of privacy features
// In a real app, we would use AES with keys.
std::string SecurityManager::encryptMessage(const std::string& message) {
    std::string encrypted = message;
    char key = 'V'; // Simple key
    for (size_t i = 0; i < message.size(); i++) {
        encrypted[i] = message[i] ^ key;
    }
    // We need to encode this to hex or base64 to store/display safely if chars become non-printable
    // But for simplicity in console (and to show "scrambled" text), we'll keep it raw
    // OR we can Hex encode it. Hex encoding is safer for JSON storage.

    std::stringstream ss;
    for (unsigned char c : encrypted) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)c;
    }
    return ss.str();
}

std::string SecurityManager::decryptMessage(const std::string& encryptedHex) {
    std::string decryptedRaw;
    for (size_t i = 0; i < encryptedHex.length(); i += 2) {
        std::string byteString = encryptedHex.substr(i, 2);
        char byte = (char)strtol(byteString.c_str(), nullptr, 16);
        decryptedRaw += byte;
    }

    std::string decrypted = decryptedRaw;
    char key = 'V';
    for (size_t i = 0; i < decrypted.size(); i++) {
        decrypted[i] = decrypted[i] ^ key;
    }
    return decrypted;
}
