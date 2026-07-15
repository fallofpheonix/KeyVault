#include <acs/cli/commands/visualize_cmd.h>
#include <acs/core/registry.h>
#include <acs/visualization/cipher_visualizer.h>
#include <acs/analysis/frequency.h>
#include <iostream>
#include <CLI/CLI.hpp>

namespace acs {

int VisualizeCommand::execute(int argc, char* argv[]) {
    CLI::App app{"Visualize cipher processes"};
    std::string text, cipher_name;
    std::vector<std::string> params;
    bool freq = false;

    app.add_option("-t,--text", text, "Text to visualize")->required();
    app.add_option("-c,--cipher", cipher_name, "Cipher to visualize");
    app.add_option("-p,--params", params, "Parameters (key=value)");
    app.add_flag("--freq", freq, "Show frequency analysis");

    CLI11_PARSE(app, argc, argv);

    CipherVisualizer viz;

    if (freq) {
        FrequencyAnalyzer fa;
        auto freqs = fa.letter_frequencies(text);
        std::cout << viz.bar_chart(freqs, "Letter Frequency Analysis");
    }

    if (!cipher_name.empty()) {
        std::unordered_map<std::string, std::string> param_map;
        for (const auto& p : params) {
            auto eq = p.find('=');
            if (eq != std::string::npos) {
                param_map[p.substr(0, eq)] = p.substr(eq + 1);
            }
        }
        std::cout << viz.visualize_encryption(text, cipher_name, param_map);
    }

    return 0;
}

} // namespace acs
