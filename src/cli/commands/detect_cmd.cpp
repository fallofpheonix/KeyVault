#include <acs/cli/commands/detect_cmd.h>
#include <acs/ai/feature_extractor.h>
#include <acs/ai/classifier.h>
#include <iostream>
#include <CLI/CLI.hpp>

namespace acs {

int DetectCommand::execute(int argc, char* argv[]) {
    CLI::App app{"AI-powered cipher detection"};
    std::string text;

    app.add_option("-t,--text", text, "Ciphertext to classify")->required();

    CLI11_PARSE(app, argc, argv);

    FeatureExtractor extractor;
    CipherClassifier classifier;

    auto features = extractor.extract(text);
    auto prediction = classifier.classify(features);

    std::cout << "\n╔══════════════════════════════════════════════════╗\n";
    std::cout << "║           AI CIPHER DETECTION REPORT              ║\n";
    std::cout << "╚══════════════════════════════════════════════════╝\n\n";

    std::cout << "── Extracted Features ──\n";
    std::cout << "  Entropy:           " << features.entropy << "\n";
    std::cout << "  Index of Coinc.:   " << features.index_of_coincidence << "\n";
    std::cout << "  Chi-Square:        " << features.chi_square << "\n";
    std::cout << "  Friedman Est:      " << features.friedman_estimate << "\n";
    std::cout << "  Unique Chars:      " << features.unique_chars << "\n\n";

    std::cout << "── Detection Results ──\n";
    std::vector<std::pair<std::string, double>> sorted(
        prediction.all_confidences.begin(), prediction.all_confidences.end()
    );
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    for (const auto& [name, conf] : sorted) {
        int bar = static_cast<int>(conf / 2);
        std::cout << "  " << name;
        for (size_t i = name.size(); i < 20; i++) std::cout << ' ';
        std::cout << " │ ";
        for (int i = 0; i < bar; i++) std::cout << '#';
        for (int i = bar; i < 50; i++) std::cout << ' ';
        std::cout << " │ " << std::fixed << std::setprecision(1) << conf << "%\n";
    }

    std::cout << "\n── Prediction ──\n";
    std::cout << "  Cipher:   " << prediction.cipher_name << "\n";
    std::cout << "  Conf.:    " << std::fixed << std::setprecision(1) << prediction.confidence << "%\n\n";

    if (!prediction.reasoning.empty()) {
        std::cout << "── Reasoning ──\n";
        for (const auto& r : prediction.reasoning) {
            std::cout << "  • " << r << "\n";
        }
        std::cout << "\n";
    }

    return 0;
}

} // namespace acs
