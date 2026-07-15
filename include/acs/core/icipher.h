#pragma once

/// @file icipher.h
/// @brief Abstract interface for all cipher implementations.

#include "result.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace acs {

/// @brief Abstract base class for all ciphers.
///
/// Every cipher in the system implements this interface, providing
/// a uniform API for encryption, decryption, and metadata queries.
///
/// Example usage:
/// @code
///   auto cipher = Registry::instance().get_cipher("caesar");
///   auto result = cipher->encrypt("HELLO", {{"shift", "3"}});
///   if (result.success) std::cout << result.output << "\n";
/// @endcode
class ICipher {
public:
    virtual ~ICipher() = default;

    /// @brief Returns metadata about this cipher.
    /// @return CipherInfo with name, category, description, and parameters.
    virtual CipherInfo info() const = 0;

    /// @brief Encrypts plaintext.
    /// @param plaintext The input text to encrypt.
    /// @param params Cipher-specific parameters (e.g., key, shift).
    /// @return CipherResult with the encrypted output.
    virtual CipherResult encrypt(
        const std::string& plaintext,
        const std::unordered_map<std::string, std::string>& params = {}
    ) = 0;

    /// @brief Decrypts ciphertext.
    /// @param ciphertext The input text to decrypt.
    /// @param params Cipher-specific parameters (e.g., key, shift).
    /// @return CipherResult with the decrypted output.
    virtual CipherResult decrypt(
        const std::string& ciphertext,
        const std::unordered_map<std::string, std::string>& params = {}
    ) = 0;

    /// @brief Whether this cipher supports decryption.
    /// @return true if decrypt() is implemented, false otherwise.
    virtual bool supports_decryption() const { return true; }
};

} // namespace acs
