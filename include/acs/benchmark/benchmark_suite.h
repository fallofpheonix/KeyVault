#pragma once

/// @file benchmark_suite.h
/// @brief Cipher performance benchmarking suite.

#include <acs/core/icipher.h>
#include <acs/core/result.h>
#include <vector>
#include <string>

namespace acs {

/// @brief Benchmarks cipher encryption/decryption performance.
class BenchmarkSuite {
public:
    /// @brief Benchmarks a single cipher.
    /// @param cipher The cipher to benchmark.
    /// @param plaintext Sample plaintext for testing.
    /// @param iterations Number of iterations (default 10000).
    BenchmarkResult benchmark(ICipher& cipher,
                               const std::string& plaintext,
                               int iterations = 10000);

    /// @brief Benchmarks multiple ciphers and returns sorted results.
    std::vector<BenchmarkResult> benchmark_all(
        const std::vector<std::shared_ptr<ICipher>>& ciphers,
        const std::string& plaintext,
        int iterations = 10000
    );

    /// @brief Formats benchmark results as an ASCII table.
    static std::string format_results(const std::vector<BenchmarkResult>& results);
};

} // namespace acs
