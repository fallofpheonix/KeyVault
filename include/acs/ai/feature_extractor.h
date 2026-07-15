#pragma once

/// @file feature_extractor.h
/// @brief Extracts statistical features from ciphertext for AI classification.

#include <string>
#include <vector>
#include <array>
#include <unordered_map>

namespace acs {

/// @brief Feature vector extracted from ciphertext for ML classification.
struct CipherFeatures {
    double entropy = 0.0;              ///< Shannon entropy.
    double index_of_coincidence = 0.0; ///< Index of coincidence.
    double chi_square = 0.0;           ///< Chi-square vs English.
    double friedman_estimate = 0.0;    ///< Friedman key length estimate.
    int estimated_key_length = 0;      ///< Kasiski key length estimate.
    int unique_chars = 0;              ///< Number of unique characters.
    double repeated_sequence_ratio = 0.0; ///< Ratio of repeated trigrams.
    std::array<double, 26> normalized_frequencies = {}; ///< Normalized letter frequencies.
    std::unordered_map<std::string, double> bigram_frequencies;  ///< Bigram distribution.
    std::unordered_map<std::string, double> trigram_frequencies; ///< Trigram distribution.
};

/// @brief Extracts features from ciphertext for AI-based cipher classification.
class FeatureExtractor {
public:
    /// @brief Extracts a full feature set from the given ciphertext.
    CipherFeatures extract(const std::string& ciphertext) const;

    /// @brief Converts features to a flat vector (for ML model input).
    std::vector<double> to_vector(const CipherFeatures& features) const;

    /// @brief Total number of features in the vector representation.
    static constexpr int FEATURE_COUNT = 33;
};

} // namespace acs
