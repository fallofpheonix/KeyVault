#include <acs/benchmark/benchmark_suite.h>
#include <chrono>
#include <algorithm>
#include <sstream>
#include <numeric>

namespace acs {

BenchmarkResult BenchmarkSuite::benchmark(ICipher& cipher,
                                            const std::string& plaintext,
                                            int iterations) {
    BenchmarkResult result;
    result.cipher_name = cipher.info().name;
    result.iterations = iterations;

    auto info = cipher.info();
    std::unordered_map<std::string, std::string> params;
    for (const auto& p : info.parameters) {
        params[p] = "1";
    }

    // Warm up
    cipher.encrypt(plaintext, params);

    // Benchmark encryption
    std::vector<double> encrypt_times;
    for (int i = 0; i < iterations; i++) {
        auto start = std::chrono::high_resolution_clock::now();
        cipher.encrypt(plaintext, params);
        auto end = std::chrono::high_resolution_clock::now();
        encrypt_times.push_back(
            std::chrono::duration<double, std::micro>(end - start).count()
        );
    }

    // Benchmark decryption (if supported)
    std::vector<double> decrypt_times;
    if (cipher.supports_decryption()) {
        auto encrypted = cipher.encrypt(plaintext, params);
        if (encrypted.success) {
            for (int i = 0; i < iterations; i++) {
                auto start = std::chrono::high_resolution_clock::now();
                cipher.decrypt(encrypted.output, params);
                auto end = std::chrono::high_resolution_clock::now();
                decrypt_times.push_back(
                    std::chrono::duration<double, std::micro>(end - start).count()
                );
            }
        }
    }

    // Calculate stats
    std::sort(encrypt_times.begin(), encrypt_times.end());
    result.encrypt_avg_us = std::accumulate(encrypt_times.begin(), encrypt_times.end(), 0.0) / iterations;
    result.encrypt_p99_us = encrypt_times[static_cast<int>(iterations * 0.99)];

    if (!decrypt_times.empty()) {
        std::sort(decrypt_times.begin(), decrypt_times.end());
        result.decrypt_avg_us = std::accumulate(decrypt_times.begin(), decrypt_times.end(), 0.0) / iterations;
        result.decrypt_p99_us = decrypt_times[static_cast<int>(iterations * 0.99)];
    }

    result.throughput_mbps = (static_cast<double>(plaintext.size()) * iterations) /
                              (result.encrypt_avg_us * iterations) / 1.0;

    return result;
}

std::vector<BenchmarkResult> BenchmarkSuite::benchmark_all(
    const std::vector<std::shared_ptr<ICipher>>& ciphers,
    const std::string& plaintext,
    int iterations) {

    std::vector<BenchmarkResult> results;
    for (auto& cipher : ciphers) {
        results.push_back(benchmark(*cipher, plaintext, iterations));
    }
    return results;
}

std::string BenchmarkSuite::format_results(const std::vector<BenchmarkResult>& results) {
    std::ostringstream oss;
    oss << "\n╔══════════════════════════════════════════════════════════╗\n";
    oss << "║              BENCHMARK RESULTS                         ║\n";
    oss << "╠══════════════════════════════════════════════════════════╣\n";
    oss << "║ Cipher        │ Encrypt (µs) │ Decrypt (µs) │ P99 (µs) ║\n";
    oss << "╠══════════════════════════════════════════════════════════╣\n";

    for (const auto& r : results) {
        oss << "║ ";
        oss << r.cipher_name;
        for (size_t i = r.cipher_name.size(); i < 14; i++) oss << ' ';
        oss << "│ ";
        char buf[32];
        snprintf(buf, sizeof(buf), "%10.2f  ", r.encrypt_avg_us);
        oss << buf << "│ ";
        snprintf(buf, sizeof(buf), "%10.2f  ", r.decrypt_avg_us);
        oss << buf << "│ ";
        snprintf(buf, sizeof(buf), "%8.2f", r.encrypt_p99_us);
        oss << buf << " ║\n";
    }

    oss << "╚══════════════════════════════════════════════════════════╝\n";
    return oss.str();
}

} // namespace acs
