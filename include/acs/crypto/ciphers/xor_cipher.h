#pragma once

/// @file xor_cipher.h
/// @brief XOR cipher implementation.

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief XOR cipher: each byte is XORed with the corresponding key byte.
///
/// Symmetric: encryption and decryption use the same operation.
/// Output is hex-encoded.
class XORCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief XOR-encrypts text with a key.
    static std::string encrypt_text(const std::string& text, const std::string& key);

    /// @brief XOR-decrypts text with a key (same as encrypt).
    static std::string decrypt_text(const std::string& text, const std::string& key);

    /// @brief Converts binary data to hex string.
    static std::string to_hex(const std::string& data);

    /// @brief Converts hex string to binary data.
    static std::string from_hex(const std::string& hex);
};

} // namespace acs
