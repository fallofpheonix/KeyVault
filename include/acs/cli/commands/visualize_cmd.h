#pragma once

/// @file visualize_cmd.h
/// @brief CLI command for encryption visualization.

#include <acs/cli/command_parser.h>

namespace acs {

/// @brief Visualizes encryption processes and frequency analysis.
///
/// Usage: acs visualize -t <text> -c <cipher> --freq
class VisualizeCommand : public Command {
public:
    explicit VisualizeCommand(class Registry& reg) : reg_(reg) {}
    std::string name() const override { return "visualize"; }
    std::string description() const override { return "Visualize encryption process and frequency analysis"; }
    int execute(int argc, char* argv[]) override;

private:
    Registry& reg_;
};

} // namespace acs
