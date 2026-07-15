#pragma once

/// @file analyze_cmd.h
/// @brief CLI command for cryptanalysis.

#include <acs/cli/command_parser.h>

namespace acs {

/// @brief Analyzes ciphertext with frequency, Kasiski, and Friedman analysis.
///
/// Usage: acs analyze -t <ciphertext>
class AnalyzeCommand : public Command {
public:
    std::string name() const override { return "analyze"; }
    std::string description() const override { return "Analyze ciphertext for cipher characteristics"; }
    int execute(int argc, char* argv[]) override;
};

} // namespace acs
