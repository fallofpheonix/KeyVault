#pragma once

/// @file ianalyzer.h
/// @brief Abstract interface for cryptanalysis analyzers.

#include "result.h"
#include <string>

namespace acs {

/// @brief Abstract base class for cryptanalysis analyzers.
///
/// Analyzers examine ciphertext and return statistical information
/// such as entropy, index of coincidence, and estimated key length.
class IAnalyzer {
public:
    virtual ~IAnalyzer() = default;

    /// @brief Returns the name of this analyzer.
    virtual std::string name() const = 0;

    /// @brief Analyzes the given ciphertext.
    /// @param ciphertext The text to analyze.
    /// @return AnalysisResult with metrics and interpretation.
    virtual AnalysisResult analyze(const std::string& ciphertext) = 0;
};

} // namespace acs
