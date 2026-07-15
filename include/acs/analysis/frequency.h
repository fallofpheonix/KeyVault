#pragma once

/// @file frequency.h
/// @brief Frequency analysis engine for cryptanalysis.

#include <acs/core/ianalyzer.h>
#include <array>
#include <string>
#include <unordered_map>

namespace acs {

/// @brief Frequency analyzer: computes letter, bigram, and trigram statistics.
///
/// Provides chi-square goodness-of-fit against English, entropy,
/// and index of coincidence calculations.
class FrequencyAnalyzer : public IAnalyzer {
public:
    std::string name() const override { return "Frequency Analysis"; }
    AnalysisResult analyze(const std::string& ciphertext) override;

    /// @brief Computes letter frequency distribution (0-25 = A-Z).
    std::array<double, 26> letter_frequencies(const std::string& text) const;

    /// @brief Computes chi-square statistic against English frequency distribution.
    double chi_square_score(const std::string& text) const;

    /// @brief Computes Shannon entropy of the letter distribution.
    double entropy(const std::string& text) const;

    /// @brief Computes the index of coincidence.
    double index_of_coincidence(const std::string& text) const;

    /// @brief Counts all bigram occurrences.
    std::unordered_map<std::string, int> bigram_counts(const std::string& text) const;

    /// @brief Counts all trigram occurrences.
    std::unordered_map<std::string, int> trigram_counts(const std::string& text) const;
};

} // namespace acs
