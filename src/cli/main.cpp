#include <acs/cli/command_parser.h>
#include <acs/cli/commands/encrypt_cmd.h>
#include <acs/cli/commands/decrypt_cmd.h>
#include <acs/cli/commands/analyze_cmd.h>
#include <acs/cli/commands/detect_cmd.h>
#include <acs/cli/commands/benchmark_cmd.h>
#include <acs/cli/commands/visualize_cmd.h>
#include <acs/cli/commands/list_cmd.h>
#include <acs/core/registry.h>
#include <iostream>

int main(int argc, char* argv[]) {
    acs::Registry& reg = acs::Registry::instance();
    reg.register_all_ciphers();

    acs::CommandParser parser;
    parser.register_command(std::make_unique<acs::EncryptCommand>(reg));
    parser.register_command(std::make_unique<acs::DecryptCommand>(reg));
    parser.register_command(std::make_unique<acs::AnalyzeCommand>());
    parser.register_command(std::make_unique<acs::DetectCommand>());
    parser.register_command(std::make_unique<acs::BenchmarkCommand>(reg));
    parser.register_command(std::make_unique<acs::VisualizeCommand>(reg));
    parser.register_command(std::make_unique<acs::ListCommand>(reg));

    return parser.run(argc, argv);
}
