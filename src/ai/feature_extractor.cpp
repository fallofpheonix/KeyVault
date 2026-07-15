#include <acs/ai/feature_extractor.h>
#include <acs/analysis/frequency.h>
#include <acs/analysis/friedman.h>
#include <cctype>
#include <set>

namespace acs {

CipherFeatures FeatureExtractor::extract(const std::string& ciphertext) const {
    CipherFeatures f;

    FrequencyAnalyzer freq_analyzer;
    FriedmanAnalyzer friedman_analyzer;

    auto freq_result = freq_analyzer.analyze(ciphertext);
    f.chi_square = freq_result.metrics.at("chi_square");
    f.entropy = freq_result.metrics.at("entropy");
    f.index_of_coincidence = freq_result.metrics.at("index_of_coincidence");

    auto friedman_result = friedman_analyzer.analyze(ciphertext);
    f.friedman_estimate = friedman_result.metrics.at("estimated_key_length");

    f.normalized_frequencies = freq_analyzer.letter_frequencies(ciphertext);

    // Unique characters
    std::set<char> unique;
    for (char ch : ciphertext) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            unique.insert(std::toupper(static_cast<unsigned char>(ch)));
        }
    }
    f.unique_chars = static_cast<int>(unique.size());

    // Repeated sequence ratio
    std::string cleaned;
    for (char ch : ciphertext) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            cleaned += std::toupper(static_cast<unsigned char>(ch));
        }
    }

    int repeated = 0;
    if (cleaned.size() >= 3) {
        for (size_t i = 0; i + 2 < cleaned.size(); i++) {
            std::string tri = cleaned.substr(i, 3);
            int count = 0;
            size_t pos = 0;
            while ((pos = cleaned.find(tri, pos)) != std::string::npos) {
                count++;
                pos += 1;
            }
            if (count > 1) repeated++;
        }
        f.repeated_sequence_ratio = static_cast<double>(repeated) / cleaned.size();
    }

    // Bigram frequencies
    auto bigrams = freq_analyzer.bigram_counts(ciphertext);
    int total_bigrams = 0;
    for (const auto& [k, v] : bigrams) total_bigrams += v;
    for (const auto& [k, v] : bigrams) {
        f.bigram_frequencies[k] = static_cast<double>(v) / std::max(1, total_bigrams);
    }

    // Trigram frequencies
    auto trigrams = freq_analyzer.trigram_counts(ciphertext);
    int total_trigrams = 0;
    for (const auto& [k, v] : trigrams) total_trigrams += v;
    for (const auto& [k, v] : trigrams) {
        f.trigram_frequencies[k] = static_cast<double>(v) / std::max(1, total_trigrams);
    }

    return f;
}

std::vector<double> FeatureExtractor::to_vector(const CipherFeatures& f) const {
    std::vector<double> v;
    v.push_back(f.entropy);
    v.push_back(f.index_of_coincidence);
    v.push_back(f.chi_square);
    v.push_back(f.friedman_estimate);
    v.push_back(static_cast<double>(f.estimated_key_length));
    v.push_back(static_cast<double>(f.unique_chars));
    v.push_back(f.repeated_sequence_ratio);
    for (int i = 0; i < 26; i++) v.push_back(f.normalized_frequencies[i]);
    return v;
}

} // namespace acs
