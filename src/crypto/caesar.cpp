#include <acs/crypto/ciphers/caesar.h>
#include <stdexcept>
#include <cctype>
#include <chrono>

namespace acs {

CipherInfo CaesarCipher::info() const {
    return {
        "Caesar", "classical",
        "Shift cipher - each letter replaced by a fixed number of positions down the alphabet",
        {"shift"},
        {"Integer shift (0-25)"}
    };
}

std::string CaesarCipher::encrypt_text(const std::string& text, int shift) {
    shift = ((shift % 26) + 26) % 26;
    std::string result;
    result.reserve(text.size());
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            char base = std::isupper(static_cast<unsigned char>(ch)) ? 'A' : 'a';
            result += static_cast<char>((ch - base + shift) % 26 + base);
        } else {
            result += ch;
        }
    }
    return result;
}

std::string CaesarCipher::decrypt_text(const std::string& text, int shift) {
    return encrypt_text(text, 26 - (shift % 26));
}

CipherResult CaesarCipher::encrypt(const std::string& plaintext,
                                    const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int shift = std::stoi(params.at("shift"));
        auto result = encrypt_text(plaintext, shift);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"shift", std::to_string(shift)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult CaesarCipher::decrypt(const std::string& ciphertext,
                                    const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int shift = std::stoi(params.at("shift"));
        auto result = decrypt_text(ciphertext, shift);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"shift", std::to_string(shift)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
