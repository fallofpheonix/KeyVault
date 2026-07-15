#include <acs/crypto/ciphers/simple_substitution.h>
#include <cctype>
#include <stdexcept>
#include <chrono>

namespace acs {

CipherInfo SimpleSubstitutionCipher::info() const {
    return {
        "SimpleSubstitution", "classical",
        "Replace each letter with a corresponding letter from a keyword-constructed alphabet",
        {"keyword"},
        {"5-letter keyword with unique characters (e.g. 'FLAMES')"}
    };
}

static std::string build_substitution_alphabet(const std::string& keyword) {
    std::string upper_kw;
    for (char ch : keyword) {
        char u = std::toupper(static_cast<unsigned char>(ch));
        if (upper_kw.find(u) == std::string::npos) {
            upper_kw += u;
        }
    }
    std::string alpha = upper_kw;
    for (char ch = 'A'; ch <= 'Z'; ch++) {
        if (alpha.find(ch) == std::string::npos) {
            alpha += ch;
        }
    }
    return alpha;
}

std::string SimpleSubstitutionCipher::encrypt_text(const std::string& text, const std::string& keyword) {
    std::string alpha = build_substitution_alphabet(keyword);
    std::string result;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            bool is_upper = std::isupper(static_cast<unsigned char>(ch));
            int idx = std::toupper(static_cast<unsigned char>(ch)) - 'A';
            char sub = alpha[idx];
            result += is_upper ? sub : static_cast<char>(std::tolower(static_cast<unsigned char>(sub)));
        } else {
            result += ch;
        }
    }
    return result;
}

std::string SimpleSubstitutionCipher::decrypt_text(const std::string& text, const std::string& keyword) {
    std::string alpha = build_substitution_alphabet(keyword);
    std::string result;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            bool is_upper = std::isupper(static_cast<unsigned char>(ch));
            char upper_ch = std::toupper(static_cast<unsigned char>(ch));
            size_t idx = alpha.find(upper_ch);
            if (idx != std::string::npos) {
                char original = static_cast<char>('A' + idx);
                result += is_upper ? original : static_cast<char>(std::tolower(static_cast<unsigned char>(original)));
            }
        } else {
            result += ch;
        }
    }
    return result;
}

CipherResult SimpleSubstitutionCipher::encrypt(const std::string& plaintext,
                                                const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::string keyword = params.at("keyword");
        if (keyword.size() != 5) {
            return {"", false, "Keyword must be exactly 5 characters", 0, {}};
        }
        auto result = encrypt_text(plaintext, keyword);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"keyword", keyword}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult SimpleSubstitutionCipher::decrypt(const std::string& ciphertext,
                                                const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::string keyword = params.at("keyword");
        if (keyword.size() != 5) {
            return {"", false, "Keyword must be exactly 5 characters", 0, {}};
        }
        auto result = decrypt_text(ciphertext, keyword);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"keyword", keyword}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
