#include <acs/crypto/ciphers/polybius.h>
#include <cctype>
#include <stdexcept>
#include <chrono>

namespace acs {

CipherInfo PolybiusCipher::info() const {
    return {
        "Polybius", "classical",
        "Encode each letter as a pair of digits from a 5x5 Polybius square",
        {"key"},
        {"5 space-separated integers (e.g. '1 2 3 4 5')"}
    };
}

static const char grid[5][5] = {
    {'A', 'B', 'C', 'D', 'E'},
    {'F', 'G', 'H', 'I', 'K'},
    {'L', 'M', 'N', 'O', 'P'},
    {'Q', 'R', 'S', 'T', 'U'},
    {'V', 'W', 'X', 'Y', 'Z'}
};

static std::pair<int, int> find_pos(char ch) {
    ch = std::toupper(static_cast<unsigned char>(ch));
    if (ch == 'J') ch = 'I';
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (grid[r][c] == ch) return {r, c};
        }
    }
    return {-1, -1};
}

std::string PolybiusCipher::encrypt_text(const std::string& text, const std::array<int, 5>& key) {
    std::string result;
    for (char ch : text) {
        if (ch == ' ') { result += ' '; continue; }
        auto [r, c] = find_pos(ch);
        if (r == -1) continue;
        result += std::to_string(key[r]);
        result += std::to_string(key[c]);
    }
    return result;
}

std::string PolybiusCipher::decrypt_text(const std::string& text, const std::array<int, 5>& key) {
    // Build reverse mapping: key_value -> index
    std::unordered_map<int, int> key_to_idx;
    for (int i = 0; i < 5; i++) {
        key_to_idx[key[i]] = i;
    }

    std::string result;
    std::string buffer;
    for (char ch : text) {
        if (ch == ' ') {
            if (!buffer.empty()) {
                result += ' ';
                buffer.clear();
            }
            continue;
        }
        buffer += ch;
        if (buffer.size() == 2) {
            int row = key_to_idx[buffer[0] - '0'];
            int col = key_to_idx[buffer[1] - '0'];
            if (row >= 0 && row < 5 && col >= 0 && col < 5) {
                result += grid[row][col];
            }
            buffer.clear();
        }
    }
    return result;
}

CipherResult PolybiusCipher::encrypt(const std::string& plaintext,
                                      const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::istringstream iss(params.at("key"));
        std::array<int, 5> key;
        for (int i = 0; i < 5; i++) iss >> key[i];
        auto result = encrypt_text(plaintext, key);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"key", params.at("key")}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult PolybiusCipher::decrypt(const std::string& ciphertext,
                                      const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        std::istringstream iss(params.at("key"));
        std::array<int, 5> key;
        for (int i = 0; i < 5; i++) iss >> key[i];
        auto result = decrypt_text(ciphertext, key);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"key", params.at("key")}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
