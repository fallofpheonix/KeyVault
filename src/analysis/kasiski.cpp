#include <acs/analysis/kasiski.h>
#include <unordered_map>
#include <cmath>
#include <numeric>

namespace acs {

std::vector<int> KasiskiAnalyzer::find_repeated_sequences(const std::string& text, int min_len) const {
    std::vector<int> positions;
    std::string cleaned;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            cleaned += std::toupper(static_cast<unsigned char>(ch));
        }
    }

    for (int len = min_len; len <= static_cast<int>(cleaned.size()) / 2; len++) {
        std::unordered_map<std::string, std::vector<int>> seq_map;
        for (size_t i = 0; i + len <= cleaned.size(); i++) {
            std::string seq = cleaned.substr(i, len);
            if (!seq_map[seq].empty()) {
                for (int pos : seq_map[seq]) {
                    positions.push_back(static_cast<int>(i) - pos);
                }
            }
            seq_map[seq].push_back(static_cast<int>(i));
        }
    }
    return positions;
}

std::vector<int> KasiskiAnalyzer::compute_distances(const std::string& text) const {
    return find_repeated_sequences(text, 3);
}

int KasiskiAnalyzer::estimate_key_length(const std::string& text) const {
    auto distances = compute_distances(text);
    if (distances.empty()) return 1;

    // Find GCD of all distances
    int gcd_val = distances[0];
    for (size_t i = 1; i < distances.size(); i++) {
        gcd_val = std::gcd(gcd_val, distances[i]);
    }

    // Factor the GCD to find most likely key length
    if (gcd_val <= 1) {
        // Fallback: use most common distance
        std::unordered_map<int, int> freq;
        for (int d : distances) {
            for (int f = 2; f <= static_cast<int>(std::sqrt(d)); f++) {
                if (d % f == 0) {
                    freq[f]++;
                    freq[d / f]++;
                }
            }
        }
        int best = 1;
        int best_count = 0;
        for (const auto& [k, v] : freq) {
            if (v > best_count) { best = k; best_count = v; }
        }
        return best;
    }
    return gcd_val;
}

AnalysisResult KasiskiAnalyzer::analyze(const std::string& ciphertext) {
    int key_len = estimate_key_length(ciphertext);
    auto distances = compute_distances(ciphertext);

    std::string interp = "Estimated key length: " + std::to_string(key_len);

    return {
        name(), static_cast<double>(key_len), interp,
        {{"estimated_key_length", static_cast<double>(key_len)},
         {"repeated_sequence_count", static_cast<double>(distances.size())}}
    };
}

} // namespace acs
