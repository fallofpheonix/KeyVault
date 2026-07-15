#pragma once

/// @file baconian.h
/// @brief Baconian cipher implementation.

#include <acs/core/icipher.h>
#include <string>

namespace acs {

/// @brief Baconian cipher: encodes each letter as a 5-bit binary string using 'a' and 'b'.
///
/// A=aaaaa, B=aaaab, ..., Z=bbaab
class BaconianCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encodes text to Baconian binary representation.
    static std::string encrypt_text(const std::string& text);

    /// @brief Decodes Baconian binary representation to text.
    static std::string decrypt_text(const std::string& binary_text);
};

} // namespace acs
