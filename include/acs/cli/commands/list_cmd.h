#pragma once

/// @file list_cmd.h
/// @brief CLI command to list available ciphers.

#include <acs/cli/command_parser.h>

namespace acs {

/// @brief Lists all registered ciphers with their parameters.
///
/// Usage: acs list
class ListCommand : public Command {
public:
    explicit ListCommand(class Registry& reg) : reg_(reg) {}
    std::string name() const override { return "list"; }
    std::string description() const override { return "List all available ciphers"; }
    int execute(int argc, char* argv[]) override;

private:
    Registry& reg_;
};

} // namespace acs
