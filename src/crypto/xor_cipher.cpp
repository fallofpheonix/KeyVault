#include <acs/crypto/ciphers/xor_cipher.h>
#include <stdexcept>
#include <cctype>
#include <sstream>
#include <iomanip>
#include <chrono>

namespace acs {

CipherInfo XORCipher::info() const {
    return {
        "XOR", "classical",
        "XOR each byte of plaintext with the corresponding byte of the key",
        {"key"},
        {"Alphabetic key string"}
    };
}

std::string XORCipher::to_hex(const std::string& data) {
    std::ostringstream oss;
    for (unsigned char ch : data) {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(ch);
    }
    return oss.str();
}

std::string XORCipher::from_hex(const std::string& hex) {
    if (hex.size() % 2 != 0) throw std::invalid_argument("Invalid hex string length");
    std::string result;
    result.reserve(hex.size() / 2);
    for (size_t i = 0; i < hex.size(); i += 2) {
        unsigned char byte = static_cast<unsigned char>(std::stoi(hex.substr(i, 2), nullptr, 16));
        result += static_cast<char>(byte);
    }
    return result;
}

std::string XORCipher::encrypt_text(const std::string& text, const std::string& key) {
    if (key.empty()) throw std::invalid_argument("Key cannot be empty");
    std::string result;
    result.reserve(text.size());
    for (size_t i = 0; i < text.size(); i++) {
        result += static_cast<char>(text[i] ^ key[i % key.size()]);
    }
    return result;
}

std::string XORCipher::decrypt_text(const std::string& text, const std::string& key) {
    return encrypt_text(text, key);
}

CipherResult XORCipher::encrypt(const std::string& plaintext,
                                 const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::string key = params.at("key");
        auto encrypted = encrypt_text(plaintext, key);
        auto hex_result = to_hex(encrypted);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {hex_result, true, "", elapsed, {{"key", key}, {"raw", encrypted}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult XORCipher::decrypt(const std::string& ciphertext,
                                 const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::string key = params.at("key");
        auto raw = from_hex(ciphertext);
        auto result = decrypt_text(raw, key);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"key", key}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
