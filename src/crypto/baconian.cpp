#include <acs/crypto/ciphers/baconian.h>
#include <cctype>
#include <stdexcept>
#include <chrono>

namespace acs {

CipherInfo BaconianCipher::info() const {
    return {
        "Baconian", "classical",
        "Encode each letter as a 5-bit binary string using 'a' and 'b' characters",
        {},
        {}
    };
}

std::string BaconianCipher::encrypt_text(const std::string& text) {
    std::string result;
    for (char ch : text) {
        char upper = std::toupper(static_cast<unsigned char>(ch));
        if (upper < 'A' || upper > 'Z') continue;

        int idx = upper - 'A';
        std::string binary;
        for (int i = 4; i >= 0; i--) {
            binary += ((idx >> i) & 1) ? 'b' : 'a';
        }
        result += binary;
    }
    return result;
}

std::string BaconianCipher::decrypt_text(const std::string& binary_text) {
    std::string result;
    std::string buffer;

    for (char ch : binary_text) {
        char lower = std::tolower(static_cast<unsigned char>(ch));
        if (lower == 'a' || lower == 'b') {
            buffer += lower;
            if (buffer.size() == 5) {
                int idx = 0;
                for (char b : buffer) {
                    idx = (idx << 1) | (b == 'b' ? 1 : 0);
                }
                if (idx >= 0 && idx <= 25) {
                    result += static_cast<char>('A' + idx);
                }
                buffer.clear();
            }
        }
    }
    return result;
}

CipherResult BaconianCipher::encrypt(const std::string& plaintext,
                                      const std::unordered_map<std::string, std::string>&) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = encrypt_text(plaintext);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
    return {result, true, "", elapsed, {}};
}

CipherResult BaconianCipher::decrypt(const std::string& ciphertext,
                                      const std::unordered_map<std::string, std::string>&) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = decrypt_text(ciphertext);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
    return {result, true, "", elapsed, {}};
}

} // namespace acs
