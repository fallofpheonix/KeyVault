#pragma once

/// @file classifier.h
/// @brief AI cipher classifier using statistical feature analysis.

#include <acs/ai/feature_extractor.h>
#include <string>
#include <vector>
#include <unordered_map>

namespace acs {

/// @brief Classifies unknown ciphertext using extracted features.
///
/// Uses a rule-based heuristic system that evaluates IC, entropy,
/// chi-square, and Friedman estimates to predict the cipher type.
class CipherClassifier {
public:
    struct Prediction {
        std::string cipher_name;   ///< Predicted cipher.
        double confidence = 0.0;   ///< Confidence (0.0-100.0).
        std::unordered_map<std::string, double> all_confidences; ///< Per-cipher scores.
        std::vector<std::string> reasoning;  ///< Explanation chain.
    };

    /// @brief Rule-based classification using statistical heuristics.
    Prediction classify_by_rules(const CipherFeatures& features);

    /// @brief Main classification entry point (delegates to rules for now).
    Prediction classify(const CipherFeatures& features);
};

} // namespace acs
