#pragma once

/// @file decrypt_cmd.h
/// @brief CLI command for decrypting ciphertext.

#include <acs/cli/command_parser.h>

namespace acs {

/// @brief Decrypts ciphertext using a specified cipher.
///
/// Usage: acs decrypt -c <cipher> -t <text> -p <key=value> ...
class DecryptCommand : public Command {
public:
    explicit DecryptCommand(class Registry& reg) : reg_(reg) {}
    std::string name() const override { return "decrypt"; }
    std::string description() const override { return "Decrypt ciphertext using a cipher"; }
    int execute(int argc, char* argv[]) override;

private:
    Registry& reg_;
};

} // namespace acs
