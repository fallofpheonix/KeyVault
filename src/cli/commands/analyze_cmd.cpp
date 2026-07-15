#include <acs/cli/commands/analyze_cmd.h>
#include <acs/analysis/frequency.h>
#include <acs/analysis/kasiski.h>
#include <acs/analysis/friedman.h>
#include <iostream>
#include <CLI/CLI.hpp>

namespace acs {

int AnalyzeCommand::execute(int argc, char* argv[]) {
    CLI::App app{"Analyze ciphertext"};
    std::string text;

    app.add_option("-t,--text", text, "Ciphertext to analyze")->required();

    CLI11_PARSE(app, argc, argv);

    std::cout << "\n╔══════════════════════════════════════════════════╗\n";
    std::cout << "║           CRYPTANALYSIS REPORT                   ║\n";
    std::cout << "╚══════════════════════════════════════════════════╝\n\n";

    FrequencyAnalyzer freq;
    auto freq_result = freq.analyze(text);
    std::cout << "── Frequency Analysis ──\n";
    std::cout << "  Chi-Square:        " << freq_result.metrics.at("chi_square") << "\n";
    std::cout << "  Entropy:           " << freq_result.metrics.at("entropy") << "\n";
    std::cout << "  Index of Coinc.:   " << freq_result.metrics.at("index_of_coincidence") << "\n";
    std::cout << "  " << freq_result.interpretation << "\n\n";

    KasiskiAnalyzer kasiski;
    auto kasiski_result = kasiski.analyze(text);
    std::cout << "── Kasiski Examination ──\n";
    std::cout << "  Est. Key Length:   " << kasiski_result.metrics.at("estimated_key_length") << "\n";
    std::cout << "  Repeated Seqs:     " << kasiski_result.metrics.at("repeated_sequence_count") << "\n\n";

    FriedmanAnalyzer friedman;
    auto friedman_result = friedman.analyze(text);
    std::cout << "── Friedman Test ──\n";
    std::cout << "  IC:                " << friedman_result.metrics.at("index_of_coincidence") << "\n";
    std::cout << "  Est. Key Length:   " << friedman_result.metrics.at("estimated_key_length") << "\n";
    std::cout << "  " << friedman_result.interpretation << "\n\n";

    return 0;
}

} // namespace acs
