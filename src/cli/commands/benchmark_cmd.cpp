#include <acs/cli/commands/benchmark_cmd.h>
#include <acs/core/registry.h>
#include <acs/benchmark/benchmark_suite.h>
#include <iostream>
#include <CLI/CLI.hpp>

namespace acs {

int BenchmarkCommand::execute(int argc, char* argv[]) {
    CLI::App app{"Benchmark cipher performance"};
    std::string cipher_name;
    int iterations = 10000;
    bool all = false;

    app.add_option("-c,--cipher", cipher_name, "Cipher to benchmark");
    app.add_option("-n,--iterations", iterations, "Number of iterations");
    app.add_flag("-a,--all", all, "Benchmark all ciphers");

    CLI11_PARSE(app, argc, argv);

    BenchmarkSuite bench;
    std::string plaintext = "The quick brown fox jumps over the lazy dog";
    std::vector<BenchmarkResult> results;

    if (all) {
        auto names = reg_.cipher_names();
        for (const auto& name : names) {
            auto cipher = reg_.get_cipher(name);
            if (cipher) {
                results.push_back(bench.benchmark(*cipher, plaintext, iterations));
            }
        }
    } else if (!cipher_name.empty()) {
        auto cipher = reg_.get_cipher(cipher_name);
        if (!cipher) {
            std::cerr << "Unknown cipher: " << cipher_name << "\n";
            return 1;
        }
        results.push_back(bench.benchmark(*cipher, plaintext, iterations));
    } else {
        std::cerr << "Specify --cipher or --all\n";
        return 1;
    }

    std::cout << BenchmarkSuite::format_results(results);
    return 0;
}

} // namespace acs
