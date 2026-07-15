#include <acs/ai/classifier.h>
#include <cmath>
#include <algorithm>

namespace acs {

CipherClassifier::Prediction CipherClassifier::classify_by_rules(const CipherFeatures& features) {
    Prediction pred;
    std::unordered_map<std::string, double> scores;

    double ic = features.index_of_coincidence;
    double entropy = features.entropy;
    double chi_sq = features.chi_square;
    double friedman = features.friedman_estimate;
    int unique = features.unique_chars;

    // Rule 1: High IC (>0.065) -> monoalphabetic
    if (ic > 0.065) {
        if (chi_sq < 50) {
            scores["Atbash"] += 30;
            pred.reasoning.push_back("High IC with low chi-square suggests Atbash (mirror substitution)");
        }
        if (chi_sq >= 50) {
            scores["Caesar"] += 25;
            scores["Affine"] += 20;
            scores["SimpleSubstitution"] += 15;
            pred.reasoning.push_back("High IC with significant frequency deviation suggests shift/substitution cipher");
        }
    }

    // Rule 2: Moderate IC (0.04-0.065) -> polyalphabetic
    if (ic > 0.04 && ic <= 0.065) {
        scores["Vigenere"] += 30;
        scores["Route"] += 15;
        scores["RailFence"] += 15;
        pred.reasoning.push_back("Moderate IC suggests polyalphabetic cipher");
    }

    // Rule 3: Low IC (<0.04) -> modern or high entropy
    if (ic <= 0.04) {
        scores["XOR"] += 25;
        pred.reasoning.push_back("Low IC suggests XOR or modern cipher");
    }

    // Rule 4: Very high entropy (>4.0) -> modern
    if (entropy > 4.0) {
        scores["XOR"] += 20;
        pred.reasoning.push_back("High entropy suggests XOR encryption");
    }

    // Rule 5: Low unique chars -> could be Baconian or Morse
    if (unique <= 3) {
        scores["Baconian"] += 40;
        pred.reasoning.push_back("Very few unique characters suggests Baconian cipher");
    }
    if (unique <= 4) {
        scores["Morse"] += 20;
    }

    // Rule 6: Only digits and spaces -> Polybius
    bool all_digits = true;
    for (char ch : features.bigram_frequencies.begin()->first) {
        if (!isdigit(static_cast<unsigned char>(ch))) all_digits = false;
    }

    // Rule 7: Friedman estimate
    if (friedman >= 1 && friedman <= 2) {
        scores["Caesar"] += 15;
        scores["Affine"] += 10;
        pred.reasoning.push_back("Friedman estimate ~1 suggests simple substitution");
    }
    if (friedman > 2 && friedman <= 8) {
        scores["Vigenere"] += 20;
        pred.reasoning.push_back("Friedman estimate " + std::to_string(static_cast<int>(friedman)) + " suggests polyalphabetic key");
    }

    // Default scores if no strong signal
    if (scores.empty()) {
        scores["Caesar"] = 10;
        scores["Vigenere"] = 10;
        scores["XOR"] = 10;
    }

    // Find winner
    double max_score = 0;
    for (const auto& [name, score] : scores) {
        if (score > max_score) { max_score = score; pred.cipher_name = name; }
    }

    // Normalize to confidence
    double total = 0;
    for (const auto& [name, score] : scores) total += score;
    for (auto& [name, score] : scores) {
        pred.all_confidences[name] = (score / total) * 100.0;
    }
    pred.confidence = (max_score / total) * 100.0;

    return pred;
}

CipherClassifier::Prediction CipherClassifier::classify(const CipherFeatures& features) {
    return classify_by_rules(features);
}

} // namespace acs
