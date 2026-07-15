#include <acs/visualization/cipher_visualizer.h>
#include <sstream>
#include <algorithm>
#include <iomanip>

namespace acs {

std::string CipherVisualizer::visualize_encryption(
    const std::string& plaintext,
    const std::string& cipher_name,
    const std::unordered_map<std::string, std::string>& params) {

    std::ostringstream oss;
    oss << "\n=== " << cipher_name << " Encryption Visualization ===\n\n";

    oss << "Step 1: Input\n  ";
    for (size_t i = 0; i < std::min(plaintext.size(), size_t(20)); i++) {
        char ch = plaintext[i];
        if (ch != ' ') {
            oss << ch << "=" << static_cast<int>(std::toupper(static_cast<unsigned char>(ch))) - 'A' << " ";
        }
    }
    if (plaintext.size() > 20) oss << "...";
    oss << "\n\n";

    oss << "Step 2: Parameters\n";
    for (const auto& [k, v] : params) {
        oss << "  " << k << " = " << v << "\n";
    }
    oss << "\n";

    return oss.str();
}

std::string CipherVisualizer::bar_chart(const std::array<double, 26>& frequencies,
                                          const std::string& title) {
    std::ostringstream oss;
    oss << "\n" << title << "\n";
    oss << std::string(50, '-') << "\n";

    double max_freq = *std::max_element(frequencies.begin(), frequencies.end());
    int bar_width = 35;

    for (int i = 0; i < 26; i++) {
        char letter = 'A' + i;
        int bar_len = (max_freq > 0) ? static_cast<int>((frequencies[i] / max_freq) * bar_width) : 0;
        oss << "  " << letter << " │ ";
        for (int j = 0; j < bar_len; j++) oss << '#';
        for (int j = bar_len; j < bar_width; j++) oss << ' ';
        oss << " │ " << std::fixed << std::setprecision(1) << frequencies[i] << "%\n";
    }

    oss << std::string(50, '-') << "\n";
    return oss.str();
}

std::string CipherVisualizer::comparison_table(const std::vector<BenchmarkResult>& results) {
    std::ostringstream oss;
    oss << "\n┌─────────────────┬──────────────┬──────────────┬──────────────┐\n";
    oss << "│ Cipher          │ Encrypt (µs) │ Decrypt (µs) │ Throughput   │\n";
    oss << "├─────────────────┼──────────────┼──────────────┼──────────────┤\n";

    for (const auto& r : results) {
        char buf[128];
        snprintf(buf, sizeof(buf), "│ %-15s │ %10.2f   │ %10.2f   │ %8.2f MB/s │",
                 r.cipher_name.c_str(), r.encrypt_avg_us, r.decrypt_avg_us, r.throughput_mbps);
        oss << buf << "\n";
    }

    oss << "└─────────────────┴──────────────┴──────────────┴──────────────┘\n";
    return oss.str();
}

} // namespace acs
