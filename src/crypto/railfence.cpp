#include <acs/crypto/ciphers/railfence.h>
#include <stdexcept>
#include <vector>
#include <chrono>

namespace acs {

CipherInfo RailFenceCipher::info() const {
    return {
        "RailFence", "classical",
        "Zigzag cipher writing plaintext in a rail-fence pattern then reading row by row",
        {"rails"},
        {"Number of rails (integer >= 2)"}
    };
}

std::string RailFenceCipher::encrypt_text(const std::string& text, int rails) {
    if (rails < 2) throw std::invalid_argument("Rails must be >= 2");
    if (rails >= static_cast<int>(text.size())) return text;

    std::vector<std::string> fence(rails);
    int rail = 0;
    int direction = 1;

    for (char ch : text) {
        fence[rail] += ch;
        if (rail == 0) direction = 1;
        else if (rail == rails - 1) direction = -1;
        rail += direction;
    }

    std::string result;
    for (const auto& row : fence) {
        result += row;
    }
    return result;
}

std::string RailFenceCipher::decrypt_text(const std::string& text, int rails) {
    if (rails < 2) throw std::invalid_argument("Rails must be >= 2");
    if (rails >= static_cast<int>(text.size())) return text;

    int n = text.size();
    std::vector<std::vector<char>> fence(rails, std::vector<char>(n, '\0'));

    // Mark positions with '#'
    int rail = 0, direction = 1;
    for (int i = 0; i < n; i++) {
        fence[rail][i] = '#';
        if (rail == 0) direction = 1;
        else if (rail == rails - 1) direction = -1;
        rail += direction;
    }

    // Fill in the characters row by row
    int idx = 0;
    for (int r = 0; r < rails; r++) {
        for (int c = 0; c < n; c++) {
            if (fence[r][c] == '#' && idx < n) {
                fence[r][c] = text[idx++];
            }
        }
    }

    // Read in zigzag order
    std::string result;
    rail = 0;
    direction = 1;
    for (int i = 0; i < n; i++) {
        result += fence[rail][i];
        if (rail == 0) direction = 1;
        else if (rail == rails - 1) direction = -1;
        rail += direction;
    }
    return result;
}

CipherResult RailFenceCipher::encrypt(const std::string& plaintext,
                                       const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int rails = std::stoi(params.at("rails"));
        auto result = encrypt_text(plaintext, rails);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"rails", std::to_string(rails)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult RailFenceCipher::decrypt(const std::string& ciphertext,
                                       const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int rails = std::stoi(params.at("rails"));
        auto result = decrypt_text(ciphertext, rails);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"rails", std::to_string(rails)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
