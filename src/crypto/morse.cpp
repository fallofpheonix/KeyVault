#include <acs/crypto/ciphers/morse.h>
#include <cctype>
#include <sstream>
#include <chrono>

namespace acs {

CipherInfo MorseCipher::info() const {
    return {
        "Morse", "classical",
        "Encode text as International Morse Code (dots and dashes)",
        {},
        {}
    };
}

const std::unordered_map<char, std::string>& MorseCipher::char_to_morse() {
    static const std::unordered_map<char, std::string> map = {
        {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
        {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
        {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
        {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
        {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
        {'Z', "--.."},
        {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
        {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
        {'8', "---.."}, {'9', "----."}
    };
    return map;
}

const std::unordered_map<std::string, char>& MorseCipher::morse_to_char() {
    static const std::unordered_map<std::string, char> map = {
        {".-", 'A'}, {"-...", 'B'}, {"-.-.", 'C'}, {"-..", 'D'}, {".", 'E'},
        {"..-.", 'F'}, {"--.", 'G'}, {"....", 'H'}, {"..", 'I'}, {".---", 'J'},
        {"-.-", 'K'}, {".-..", 'L'}, {"--", 'M'}, {"-.", 'N'}, {"---", 'O'},
        {".--.", 'P'}, {"--.-", 'Q'}, {".-.", 'R'}, {"...", 'S'}, {"-", 'T'},
        {"..-", 'U'}, {"...-", 'V'}, {".--", 'W'}, {"-..-", 'X'}, {"-.--", 'Y'},
        {"--..", 'Z'},
        {"-----", '0'}, {".----", '1'}, {"..---", '2'}, {"...--", '3'},
        {"....-", '4'}, {".....", '5'}, {"-....", '6'}, {"--...", '7'},
        {"---..", '8'}, {"----.", '9'}
    };
    return map;
}

std::string MorseCipher::encrypt_text(const std::string& text) {
    const auto& char_map = char_to_morse();
    std::ostringstream oss;
    bool first_word = true;

    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        if (ch == ' ') {
            if (i + 1 < text.size() && text[i + 1] != ' ') {
                oss << "  ";
            }
            continue;
        }
        auto it = char_map.find(std::toupper(static_cast<unsigned char>(ch)));
        if (it != char_map.end()) {
            if (!first_word) oss << ' ';
            oss << it->second;
            first_word = false;
        }
    }
    return oss.str();
}

std::string MorseCipher::decrypt_text(const std::string& morse) {
    const auto& morse_map = morse_to_char();
    std::string result;
    std::string token;

    for (size_t i = 0; i < morse.size(); i++) {
        char ch = morse[i];
        if (ch == ' ') {
            if (!token.empty()) {
                auto it = morse_map.find(token);
                if (it != morse_map.end()) result += it->second;
                token.clear();
            }
            // Check for double space (word separator)
            if (i + 1 < morse.size() && morse[i + 1] == ' ') {
                result += ' ';
                i++; // skip second space
            }
        } else {
            token += ch;
        }
    }
    if (!token.empty()) {
        auto it = morse_map.find(token);
        if (it != morse_map.end()) result += it->second;
    }
    return result;
}

CipherResult MorseCipher::encrypt(const std::string& plaintext,
                                   const std::unordered_map<std::string, std::string>&) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = encrypt_text(plaintext);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
    return {result, true, "", elapsed, {}};
}

CipherResult MorseCipher::decrypt(const std::string& ciphertext,
                                   const std::unordered_map<std::string, std::string>&) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = decrypt_text(ciphertext);
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
    return {result, true, "", elapsed, {}};
}

} // namespace acs
