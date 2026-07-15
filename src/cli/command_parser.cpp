#include <acs/cli/command_parser.h>
#include <iostream>
#include <iomanip>

namespace acs {

void CommandParser::register_command(std::unique_ptr<Command> cmd) {
    commands_.push_back(std::move(cmd));
}

void CommandParser::print_help() const {
    std::cout << "\n╔══════════════════════════════════════════════════╗\n";
    std::cout << "║       AI Cryptography Studio v0.1.0              ║\n";
    std::cout << "║       Cryptographic Analysis Platform             ║\n";
    std::cout << "╚══════════════════════════════════════════════════╝\n\n";
    std::cout << "Usage: acs <command> [options]\n\n";
    std::cout << "Commands:\n";
    for (const auto& cmd : commands_) {
        std::cout << "  " << std::setw(16) << std::left << cmd->name()
                  << "  " << cmd->description() << "\n";
    }
    std::cout << "\nUse 'acs <command> --help' for command-specific help.\n\n";
}

int CommandParser::run(int argc, char* argv[]) {
    if (argc < 2) {
        print_help();
        return 0;
    }

    std::string cmd_name = argv[1];

    if (cmd_name == "--help" || cmd_name == "-h") {
        print_help();
        return 0;
    }

    for (auto& cmd : commands_) {
        if (cmd->name() == cmd_name) {
            // Pass argc-1, argv+1 to skip the command name
            return cmd->execute(argc - 1, argv + 1);
        }
    }

    std::cerr << "Unknown command: " << cmd_name << "\n";
    std::cerr << "Use 'acs --help' to see available commands.\n";
    return 1;
}

} // namespace acs
