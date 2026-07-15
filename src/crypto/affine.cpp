#include <acs/crypto/ciphers/affine.h>
#include <stdexcept>
#include <cctype>
#include <numeric>
#include <chrono>

namespace acs {

CipherInfo AffineCipher::info() const {
    return {
        "Affine", "classical",
        "Monoalphabetic substitution using affine transformation E(x) = (ax + b) mod 26",
        {"a", "b"},
        {"Multiplier a (must be coprime with 26)", "Shift b (0-25)"}
    };
}

int AffineCipher::mod_inverse(int a, int m) {
    a = ((a % m) + m) % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    throw std::invalid_argument("Modular inverse does not exist (a must be coprime with 26)");
}

std::string AffineCipher::encrypt_text(const std::string& text, int a, int b) {
    if (std::gcd(a, 26) != 1) {
        throw std::invalid_argument("a must be coprime with 26");
    }
    std::string result;
    result.reserve(text.size());
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            char base = std::isupper(static_cast<unsigned char>(ch)) ? 'A' : 'a';
            int x = ch - base;
            int encrypted = (a * x + b) % 26;
            result += static_cast<char>(encrypted + base);
        } else {
            result += ch;
        }
    }
    return result;
}

std::string AffineCipher::decrypt_text(const std::string& text, int a, int b) {
    int a_inv = mod_inverse(a);
    std::string result;
    result.reserve(text.size());
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            char base = std::isupper(static_cast<unsigned char>(ch)) ? 'A' : 'a';
            int y = ch - base;
            int decrypted = (a_inv * (y - b + 26)) % 26;
            result += static_cast<char>(decrypted + base);
        } else {
            result += ch;
        }
    }
    return result;
}

CipherResult AffineCipher::encrypt(const std::string& plaintext,
                                    const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int a = std::stoi(params.at("a"));
        int b = std::stoi(params.at("b"));
        auto result = encrypt_text(plaintext, a, b);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"a", std::to_string(a)}, {"b", std::to_string(b)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult AffineCipher::decrypt(const std::string& ciphertext,
                                    const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int a = std::stoi(params.at("a"));
        int b = std::stoi(params.at("b"));
        auto result = decrypt_text(ciphertext, a, b);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"a", std::to_string(a)}, {"b", std::to_string(b)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
