#pragma once

/// @file atbash.h
/// @brief Atbash cipher implementation (mirror substitution).

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief Atbash cipher: replaces each letter with its alphabet mirror (A<->Z, B<->Y).
///
/// Self-inverse: applying Atbash twice returns the original text.
class AtbashCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Applies Atbash transformation (symmetric: encrypt == decrypt).
    static std::string transform(const std::string& text);
};

} // namespace acs
