#include <acs/crypto/ciphers/vigenere.h>
#include <stdexcept>
#include <cctype>
#include <chrono>

namespace acs {

CipherInfo VigenereCipher::info() const {
    return {
        "Vigenere", "classical",
        "Polyalphabetic substitution using a repeating keyword",
        {"key"},
        {"Alphabetic keyword (e.g. 'SECRET')"}
    };
}

std::string VigenereCipher::encrypt_text(const std::string& text, const std::string& key) {
    if (key.empty()) throw std::invalid_argument("Key cannot be empty");
    for (char ch : key) {
        if (!std::isalpha(static_cast<unsigned char>(ch))) {
            throw std::invalid_argument("Key must contain only letters");
        }
    }

    std::string result;
    result.reserve(text.size());
    int key_idx = 0;

    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            char base = std::isupper(static_cast<unsigned char>(ch)) ? 'A' : 'a';
            char k = std::toupper(static_cast<unsigned char>(key[key_idx % key.size()])) - 'A';
            result += static_cast<char>((ch - base + k) % 26 + base);
            key_idx++;
        } else {
            result += ch;
        }
    }
    return result;
}

std::string VigenereCipher::decrypt_text(const std::string& text, const std::string& key) {
    if (key.empty()) throw std::invalid_argument("Key cannot be empty");

    std::string result;
    result.reserve(text.size());
    int key_idx = 0;

    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            char base = std::isupper(static_cast<unsigned char>(ch)) ? 'A' : 'a';
            char k = std::toupper(static_cast<unsigned char>(key[key_idx % key.size()])) - 'A';
            result += static_cast<char>((ch - base - k + 26) % 26 + base);
            key_idx++;
        } else {
            result += ch;
        }
    }
    return result;
}

CipherResult VigenereCipher::encrypt(const std::string& plaintext,
                                      const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::string key = params.at("key");
        auto result = encrypt_text(plaintext, key);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"key", key}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult VigenereCipher::decrypt(const std::string& ciphertext,
                                      const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::string key = params.at("key");
        auto result = decrypt_text(ciphertext, key);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"key", key}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
