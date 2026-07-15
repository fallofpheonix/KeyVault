#include <acs/analysis/friedman.h>
#include <cmath>
#include <cctype>

namespace acs {

double FriedmanAnalyzer::index_of_coincidence(const std::string& text) const {
    std::array<int, 26> count = {};
    int n = 0;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            count[std::toupper(static_cast<unsigned char>(ch)) - 'A']++;
            n++;
        }
    }
    if (n <= 1) return 0.0;
    double ic = 0.0;
    for (int i = 0; i < 26; i++) {
        ic += static_cast<double>(count[i]) * (count[i] - 1);
    }
    return ic / (static_cast<double>(n) * (n - 1));
}

double FriedmanAnalyzer::friedman_estimate(const std::string& text) const {
    double ic = index_of_coincidence(text);
    double n = 0;
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) n++;
    }
    if (n <= 1 || ic == 0) return 0.0;

    double kappa_r = 0.0667; // English
    double kappa_p = 0.0385; // Random
    return (kappa_r - kappa_p) / (ic - kappa_p);
}

AnalysisResult FriedmanAnalyzer::analyze(const std::string& ciphertext) {
    double ic = index_of_coincidence(ciphertext);
    double est_key_len = friedman_estimate(ciphertext);

    std::string interp;
    if (ic > 0.065) interp = "High IC: likely monoalphabetic (Caesar, Affine, Atbash, Substitution)";
    else if (ic > 0.045) interp = "Moderate IC: likely polyalphabetic (Vigenere, Route)";
    else interp = "Low IC: likely modern cipher or random data";

    return {
        name(), est_key_len, interp,
        {{"index_of_coincidence", ic}, {"estimated_key_length", est_key_len}}
    };
}

} // namespace acs
