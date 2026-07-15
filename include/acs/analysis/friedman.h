#pragma once

/// @file friedman.h
/// @brief Friedman test for cipher identification and key length estimation.

#include <acs/core/ianalyzer.h>
#include <string>

namespace acs {

/// @brief Friedman analyzer: uses index of coincidence to estimate key length.
///
/// The Friedman test provides a statistical estimate of the key length
/// based on the expected vs observed index of coincidence.
class FriedmanAnalyzer : public IAnalyzer {
public:
    std::string name() const override { return "Friedman Test"; }
    AnalysisResult analyze(const std::string& ciphertext) override;

    /// @brief Estimates key length using the Friedman formula.
    double friedman_estimate(const std::string& text) const;

    /// @brief Computes the index of coincidence.
    double index_of_coincidence(const std::string& text) const;
};

} // namespace acs
