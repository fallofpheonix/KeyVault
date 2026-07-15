#pragma once

/// @file detect_cmd.h
/// @brief CLI command for AI-powered cipher detection.

#include <acs/cli/command_parser.h>

namespace acs {

/// @brief Detects cipher type using AI feature extraction and classification.
///
/// Usage: acs detect -t <ciphertext>
class DetectCommand : public Command {
public:
    std::string name() const override { return "detect"; }
    std::string description() const override { return "AI-powered cipher detection and classification"; }
    int execute(int argc, char* argv[]) override;
};

} // namespace acs
