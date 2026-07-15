#pragma once

/// @file route.h
/// @brief Route cipher implementation (spiral transposition).

#include <acs/core/icipher.h>
#include <string>
#include <vector>

namespace acs {

/// @brief Route cipher: writes text in a grid and reads in a spiral pattern.
///
/// Encryption fills the grid row-by-row, then reads clockwise from top-right.
/// Decryption reverses the spiral traversal.
class RouteCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encrypts text using spiral route transposition.
    /// @param text Input text (non-alpha chars are stripped).
    /// @param columns Number of columns in the grid.
    static std::string encrypt_text(const std::string& text, int columns);

    /// @brief Decrypts text using spiral route transposition.
    static std::string decrypt_text(const std::string& text, int columns);
};

} // namespace acs
