#pragma once

/// @file result.h
/// @brief Unified result types for ciphers, analyzers, attacks, and benchmarks.

#include <string>
#include <vector>
#include <unordered_map>

namespace acs {

/// @brief Result returned by cipher encrypt/decrypt operations.
struct CipherResult {
    std::string output;     ///< The resulting ciphertext or plaintext.
    bool success = false;   ///< Whether the operation succeeded.
    std::string error;      ///< Error message if success is false.
    double elapsed_us = 0.0;///< Execution time in microseconds.
    std::unordered_map<std::string, std::string> metadata; ///< Operation-specific metadata.
};

/// @brief Metadata describing a cipher's capabilities and parameters.
struct CipherInfo {
    std::string name;        ///< Cipher name (e.g., "Caesar", "Vigenere").
    std::string category;    ///< Category: "classical" or "modern".
    std::string description; ///< Human-readable description.
    std::vector<std::string> parameters; ///< Parameter names (e.g., "shift", "key").
    std::vector<std::string> param_descriptions; ///< Descriptions for each parameter.
};

/// @brief Result from a cryptanalysis analyzer.
struct AnalysisResult {
    std::string analyzer_name;   ///< Name of the analyzer.
    double score = 0.0;          ///< Numeric score (e.g., chi-square, estimated key length).
    std::string interpretation;  ///< Human-readable interpretation.
    std::unordered_map<std::string, double> metrics; ///< Named metric values.
};

/// @brief Result from a cryptanalysis attack attempt.
struct AttackResult {
    std::string method;              ///< Attack method name.
    std::string recovered_key;       ///< The key recovered, if any.
    std::string recovered_plaintext; ///< The plaintext recovered, if any.
    double confidence = 0.0;         ///< Confidence in the result (0.0-1.0).
    int iterations = 0;              ///< Number of iterations performed.
    bool success = false;            ///< Whether the attack succeeded.
};

/// @brief Performance benchmark result for a single cipher.
struct BenchmarkResult {
    std::string cipher_name;         ///< Cipher name.
    double encrypt_avg_us = 0.0;     ///< Average encryption time in microseconds.
    double decrypt_avg_us = 0.0;     ///< Average decryption time in microseconds.
    double encrypt_p99_us = 0.0;     ///< 99th percentile encryption time.
    double decrypt_p99_us = 0.0;     ///< 99th percentile decryption time.
    size_t peak_memory_bytes = 0;    ///< Peak memory usage in bytes.
    double throughput_mbps = 0.0;    ///< Throughput in MB/s.
    int iterations = 0;              ///< Number of benchmark iterations.
};

/// @brief AI cipher detection prediction result.
struct Prediction {
    std::string cipher_name;   ///< Predicted cipher name.
    double confidence = 0.0;   ///< Confidence score (0.0-100.0).
    std::unordered_map<std::string, double> all_confidences; ///< Confidence per cipher.
    std::vector<std::string> reasoning;  ///< Explanation of the prediction.
};

} // namespace acs
