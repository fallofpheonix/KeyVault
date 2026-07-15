#include <acs/analysis/frequency.h>
#include <cmath>
#include <cctype>
#include <algorithm>

namespace acs {

static constexpr double ENGLISH_FREQ[26] = {
    8.167, 1.492, 2.782, 4.253, 12.702, 2.228, 2.015, 6.094,
    6.966, 0.153, 0.772, 4.025, 2.406, 6.749, 7.507, 1.929,
    0.095, 5.987, 6.327, 9.056, 2.758, 0.978, 2.360, 0.150,
    1.974, 0.074
};

std::array<double, 26> FrequencyAnalyzer::letter_frequencies(const std::string& text) const {
    std::array<double, 26> freq = {};
    int total = 0;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            freq[std::toupper(static_cast<unsigned char>(ch)) - 'A']++;
            total++;
        }
    }
    if (total > 0) {
        for (int i = 0; i < 26; i++) {
            freq[i] = (freq[i] / total) * 100.0;
        }
    }
    return freq;
}

double FrequencyAnalyzer::chi_square_score(const std::string& text) const {
    auto freq = letter_frequencies(text);
    int total = 0;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) total++;
    }
    if (total == 0) return 0.0;

    double chi_sq = 0.0;
    for (int i = 0; i < 26; i++) {
        double expected = (ENGLISH_FREQ[i] / 100.0) * total;
        double observed = (freq[i] / 100.0) * total;
        if (expected > 0) {
            chi_sq += ((observed - expected) * (observed - expected)) / expected;
        }
    }
    return chi_sq;
}

double FrequencyAnalyzer::entropy(const std::string& text) const {
    auto freq = letter_frequencies(text);
    double entropy = 0.0;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            double p = freq[i] / 100.0;
            entropy -= p * std::log2(p);
        }
    }
    return entropy;
}

double FrequencyAnalyzer::index_of_coincidence(const std::string& text) const {
    std::array<int, 26> count = {};
    int n = 0;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            count[std::toupper(static_cast<unsigned char>(ch)) - 'A']++;
            n++;
        }
    }
    if (n <= 1) return 0.0;
    double ic = 0.0;
    for (int i = 0; i < 26; i++) {
        ic += count[i] * (count[i] - 1);
    }
    return ic / (n * (n - 1));
}

std::unordered_map<std::string, int> FrequencyAnalyzer::bigram_counts(const std::string& text) const {
    std::unordered_map<std::string, int> counts;
    std::string cleaned;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            cleaned += std::toupper(static_cast<unsigned char>(ch));
        }
    }
    for (size_t i = 0; i + 1 < cleaned.size(); i++) {
        counts[cleaned.substr(i, 2)]++;
    }
    return counts;
}

std::unordered_map<std::string, int> FrequencyAnalyzer::trigram_counts(const std::string& text) const {
    std::unordered_map<std::string, int> counts;
    std::string cleaned;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            cleaned += std::toupper(static_cast<unsigned char>(ch));
        }
    }
    for (size_t i = 0; i + 2 < cleaned.size(); i++) {
        counts[cleaned.substr(i, 3)]++;
    }
    return counts;
}

AnalysisResult FrequencyAnalyzer::analyze(const std::string& ciphertext) {
    auto freq = letter_frequencies(ciphertext);
    double chi_sq = chi_square_score(ciphertext);
    double ent = entropy(ciphertext);
    double ic = index_of_coincidence(ciphertext);

    std::string interp;
    if (ic > 0.06) interp = "High IC suggests monoalphabetic cipher";
    else if (ic > 0.04) interp = "Moderate IC suggests polyalphabetic cipher";
    else interp = "Low IC suggests modern cipher or high entropy text";

    return {
        name(), chi_sq, interp,
        {{"chi_square", chi_sq}, {"entropy", ent}, {"index_of_coincidence", ic}}
    };
}

} // namespace acs
