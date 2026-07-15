#pragma once

/// @file affine.h
/// @brief Affine cipher implementation.

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief Affine cipher: monoalphabetic substitution using E(x) = (ax + b) mod 26.
///
/// Requires 'a' to be coprime with 26. Decryption uses the modular inverse of 'a'.
class AffineCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encrypts text using affine transformation.
    /// @param text Input text.
    /// @param a Multiplier (must be coprime with 26).
    /// @param b Shift value (0-25).
    static std::string encrypt_text(const std::string& text, int a, int b);

    /// @brief Decrypts text using affine transformation.
    static std::string decrypt_text(const std::string& text, int a, int b);

    /// @brief Computes the modular multiplicative inverse.
    /// @param a The value to invert.
    /// @param m The modulus (default 26).
    /// @return x such that (a*x) mod m == 1.
    static int mod_inverse(int a, int m = 26);
};

} // namespace acs
