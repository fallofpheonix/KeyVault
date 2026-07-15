#pragma once

/// @file simple_substitution.h
/// @brief Simple substitution cipher implementation.

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief Simple substitution cipher: each letter maps to a unique replacement.
///
/// The substitution alphabet is constructed from a 5-letter keyword,
/// followed by the remaining letters in order.
class SimpleSubstitutionCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encrypts text using the keyword-based substitution.
    /// @param text Input text.
    /// @param keyword 5-letter keyword with unique characters.
    static std::string encrypt_text(const std::string& text, const std::string& keyword);

    /// @brief Decrypts text using the keyword-based substitution.
    static std::string decrypt_text(const std::string& text, const std::string& keyword);
};

} // namespace acs
