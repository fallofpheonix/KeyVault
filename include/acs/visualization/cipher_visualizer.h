#pragma once

/// @file cipher_visualizer.h
/// @brief Visualization engine for encryption processes and analysis.

#include <acs/core/icipher.h>
#include <acs/benchmark/benchmark_suite.h>
#include <string>
#include <array>

namespace acs {

/// @brief Generates visual representations of encryption and analysis.
class CipherVisualizer {
public:
    /// @brief Shows step-by-step encryption visualization.
    std::string visualize_encryption(
        const std::string& plaintext,
        const std::string& cipher_name,
        const std::unordered_map<std::string, std::string>& params
    );

    /// @brief Generates an ASCII bar chart of letter frequencies.
    std::string bar_chart(const std::array<double, 26>& frequencies,
                           const std::string& title = "Letter Frequency Distribution");

    /// @brief Generates a comparison table for benchmark results.
    std::string comparison_table(const std::vector<BenchmarkResult>& results);
};

} // namespace acs
