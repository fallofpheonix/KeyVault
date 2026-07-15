#pragma once

/// @file command_parser.h
/// @brief CLI command framework with subcommand dispatch.

#include <string>
#include <vector>
#include <functional>
#include <unordered_map>

namespace acs {

/// @brief Abstract base class for CLI subcommands.
class Command {
public:
    virtual ~Command() = default;

    /// @brief Returns the command name (e.g., "encrypt", "decrypt").
    virtual std::string name() const = 0;

    /// @brief Returns a short description of the command.
    virtual std::string description() const = 0;

    /// @brief Executes the command with given arguments.
    /// @param argc Argument count (command name already consumed).
    /// @param argv Argument vector.
    /// @return Exit code (0 for success).
    virtual int execute(int argc, char* argv[]) = 0;
};

/// @brief Parses CLI arguments and dispatches to subcommands.
class CommandParser {
public:
    /// @brief Registers a subcommand.
    void register_command(std::unique_ptr<Command> cmd);

    /// @brief Runs the parser and dispatches to the matched command.
    int run(int argc, char* argv[]);

    /// @brief Prints the help banner with all registered commands.
    void print_help() const;

private:
    std::vector<std::unique_ptr<Command>> commands_;
};

} // namespace acs
