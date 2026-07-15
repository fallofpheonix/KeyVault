#include <acs/crypto/ciphers/atbash.h>
#include <cctype>
#include <chrono>

namespace acs {

CipherInfo AtbashCipher::info() const {
    return {
        "Atbash", "classical",
        "Replace each letter with its mirror in the alphabet (A<->Z, B<->Y, etc.)",
        {},
        {}
    };
}

std::string AtbashCipher::transform(const std::string& text) {
    std::string result;
    result.reserve(text.size());
    for (char ch : text) {
        if (std::isupper(static_cast<unsigned char>(ch))) {
            result += static_cast<char>('Z' - (ch - 'A'));
        } else if (std::islower(static_cast<unsigned char>(ch))) {
            result += static_cast<char>('z' - (ch - 'a'));
        } else {
            result += ch;
        }
    }
    return result;
}

CipherResult AtbashCipher::encrypt(const std::string& plaintext,
                                    const std::unordered_map<std::string, std::string>&) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = transform(plaintext);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
    return {result, true, "", elapsed, {}};
}

CipherResult AtbashCipher::decrypt(const std::string& ciphertext,
                                    const std::unordered_map<std::string, std::string>& params) {
    return encrypt(ciphertext, params);
}

} // namespace acs
