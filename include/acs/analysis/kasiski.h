#pragma once

/// @file kasiski.h
/// @brief Kasiski examination for Vigenere key length estimation.

#include <acs/core/ianalyzer.h>
#include <string>
#include <vector>

namespace acs {

/// @brief Kasiski analyzer: finds repeated sequences and estimates key length.
///
/// Works by finding repeated substrings in the ciphertext, computing the
/// GCD of their distances, and using that to estimate the key length.
class KasiskiAnalyzer : public IAnalyzer {
public:
    std::string name() const override { return "Kasiski Examination"; }
    AnalysisResult analyze(const std::string& ciphertext) override;

    /// @brief Finds positions of repeated sequences of given minimum length.
    std::vector<int> find_repeated_sequences(const std::string& text, int min_len = 3) const;

    /// @brief Computes distances between repeated sequences.
    std::vector<int> compute_distances(const std::string& text) const;

    /// @brief Estimates the key length from repeated sequence distances.
    int estimate_key_length(const std::string& text) const;
};

} // namespace acs
