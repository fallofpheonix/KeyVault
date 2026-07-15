#pragma once

/// @file vigenere.h
/// @brief Vigenere cipher implementation (polyalphabetic substitution).

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief Vigenere cipher: polyalphabetic substitution using a repeating keyword.
///
/// Each letter is shifted by the corresponding key letter's position in the alphabet.
class VigenereCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encrypts text with a Vigenere keyword.
    /// @param text Input text.
    /// @param key Alphabetic keyword (e.g., "SECRET").
    static std::string encrypt_text(const std::string& text, const std::string& key);

    /// @brief Decrypts text with a Vigenere keyword.
    static std::string decrypt_text(const std::string& text, const std::string& key);
};

} // namespace acs
