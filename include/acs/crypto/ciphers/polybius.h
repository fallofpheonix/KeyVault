#pragma once

/// @file polybius.h
/// @brief Polybius square cipher implementation.

#include <acs/core/icipher.h>
#include <string>
#include <array>

namespace acs {

/// @brief Polybius square cipher: encodes each letter as a pair of digits.
///
/// Uses a 5x5 grid (I and J share a cell) with a key defining row/column order.
class PolybiusCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encodes text using a Polybius square with the given key.
    /// @param text Input text.
    /// @param key Array of 5 integers defining the square layout.
    static std::string encrypt_text(const std::string& text, const std::array<int, 5>& key);

    /// @brief Decodes Polybius-encoded text.
    static std::string decrypt_text(const std::string& text, const std::array<int, 5>& key);
};

} // namespace acs
