#pragma once

/// @file morse.h
/// @brief International Morse Code encoder/decoder.

#include <acs/core/icipher.h>
#include <string>
#include <unordered_map>

namespace acs {

/// @brief Morse cipher: encodes letters and digits as dot-dash sequences.
class MorseCipher : public ICipher {
public:
    CipherInfo info() const override;
    CipherResult encrypt(const std::string& plaintext,
                          const std::unordered_map<std::string, std::string>& params) override;
    CipherResult decrypt(const std::string& ciphertext,
                          const std::unordered_map<std::string, std::string>& params) override;
    bool supports_decryption() const override { return true; }

    /// @brief Encodes text to Morse code.
    /// @param text Input text (letters and digits).
    /// @return Morse string with spaces between letters, double-space between words.
    static std::string encrypt_text(const std::string& text);

    /// @brief Decodes Morse code to text.
    static std::string decrypt_text(const std::string& morse);

    /// @brief Returns the character-to-Morse lookup table.
    static const std::unordered_map<char, std::string>& char_to_morse();

    /// @brief Returns the Morse-to-character lookup table.
    static const std::unordered_map<std::string, char>& morse_to_char();
};

} // namespace acs
