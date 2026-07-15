#pragma once

/// @file benchmark_cmd.h
/// @brief CLI command for cipher benchmarking.

#include <acs/cli/command_parser.h>

namespace acs {

/// @brief Benchmarks cipher encryption/decryption speed.
///
/// Usage: acs benchmark -c <cipher> -n <iterations> | acs benchmark -a
class BenchmarkCommand : public Command {
public:
    explicit BenchmarkCommand(class Registry& reg) : reg_(reg) {}
    std::string name() const override { return "benchmark"; }
    std::string description() const override { return "Benchmark cipher performance"; }
    int execute(int argc, char* argv[]) override;

private:
    Registry& reg_;
};

} // namespace acs
