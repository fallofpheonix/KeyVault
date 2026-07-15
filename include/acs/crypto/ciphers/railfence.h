#pragma once

/// @file railfence.h
/// @brief Rail Fence cipher implementation (zigzag transposition).

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief Rail Fence cipher: writes text in a zigzag pattern across N rails.
///
/// Encryption reads row-by-row. Decryption reverses the zigzag placement.
class RailFenceCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encrypts text with rail fence transposition.
    /// @param text Input text.
    /// @param rails Number of rails (>= 2).
    static std::string encrypt_text(const std::string& text, int rails);

    /// @brief Decrypts text with rail fence transposition.
    static std::string decrypt_text(const std::string& text, int rails);
};

} // namespace acs
