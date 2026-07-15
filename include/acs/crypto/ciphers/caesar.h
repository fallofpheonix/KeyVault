#pragma once

/// @file caesar.h
/// @brief Caesar cipher implementation (shift cipher).

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief Caesar cipher: each letter is shifted by a fixed number of positions.
///
/// E(x) = (x + shift) mod 26
/// D(y) = (y - shift) mod 26
///
/// Example: shift=3, A->D, B->E, ..., Z->C
class CaesarCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encrypts text with a Caesar shift (convenience method).
    /// @param text Input text (preserves case and non-alpha).
    /// @param shift Shift value (0-25).
    static std::string encrypt_text(const std::string& text, int shift);

    /// @brief Decrypts text with a Caesar shift (convenience method).
    static std::string decrypt_text(const std::string& text, int shift);
};

} // namespace acs
