#include <acs/crypto/ciphers/route.h>
#include <cctype>
#include <vector>
#include <stdexcept>
#include <chrono>

namespace acs {

CipherInfo RouteCipher::info() const {
    return {
        "Route", "classical",
        "Write text in a grid then read in a spiral pattern",
        {"columns"},
        {"Number of columns (integer >= 2)"}
    };
}

std::string RouteCipher::encrypt_text(const std::string& text, int columns) {
    if (columns < 2) throw std::invalid_argument("Columns must be >= 2");

    std::string cleaned;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            cleaned += std::toupper(static_cast<unsigned char>(ch));
        }
    }

    int rows = static_cast<int>(cleaned.size() + columns - 1) / columns;
    std::vector<std::vector<char>> grid(rows, std::vector<char>(columns, 'X'));

    int idx = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (idx < static_cast<int>(cleaned.size())) {
                grid[r][c] = cleaned[idx++];
            }
        }
    }

    std::string result;
    int top = 0, bottom = rows - 1, left = 0, right = columns - 1;

    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; c++) result += grid[top][c];
        top++;
        for (int r = top; r <= bottom; r++) result += grid[r][right];
        right--;
        if (top <= bottom) {
            for (int c = right; c >= left; c--) result += grid[bottom][c];
            bottom--;
        }
        if (left <= right) {
            for (int r = bottom; r >= top; r--) result += grid[r][left];
            left++;
        }
    }
    return result;
}

std::string RouteCipher::decrypt_text(const std::string& text, int columns) {
    if (columns < 2) throw std::invalid_argument("Columns must be >= 2");

    int rows = static_cast<int>(text.size() + columns - 1) / columns;
    std::vector<std::vector<char>> grid(rows, std::vector<char>(columns, 'X'));

    // Fill spiral order
    int top = 0, bottom = rows - 1, left = 0, right = columns - 1;
    int idx = 0;

    while (top <= bottom && left <= right) {
        for (int c = left; c <= right && idx < static_cast<int>(text.size()); c++)
            grid[top][c] = text[idx++];
        top++;
        for (int r = top; r <= bottom && idx < static_cast<int>(text.size()); r++)
            grid[r][right] = text[idx++];
        right--;
        if (top <= bottom) {
            for (int c = right; c >= left && idx < static_cast<int>(text.size()); c--)
                grid[bottom][c] = text[idx++];
            bottom--;
        }
        if (left <= right) {
            for (int r = bottom; r >= top && idx < static_cast<int>(text.size()); r--)
                grid[r][left] = text[idx++];
            left++;
        }
    }

    // Read row by row
    std::string result;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (grid[r][c] != 'X') result += grid[r][c];
        }
    }
    return result;
}

CipherResult RouteCipher::encrypt(const std::string& plaintext,
                                   const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int columns = std::stoi(params.at("columns"));
        auto result = encrypt_text(plaintext, columns);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"columns", std::to_string(columns)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

CipherResult RouteCipher::decrypt(const std::string& ciphertext,
                                   const std::unordered_map<std::string, std::string>& params) {
    auto start = std::chrono::high_resolution_clock::now();
    try {
        int columns = std::stoi(params.at("columns"));
        auto result = decrypt_text(ciphertext, columns);
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::micro>(end - start).count();
        return {result, true, "", elapsed, {{"columns", std::to_string(columns)}}};
    } catch (const std::exception& e) {
        return {"", false, e.what(), 0, {}};
    }
}

} // namespace acs
