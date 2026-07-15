#pragma once

/// @file encrypt_cmd.h
/// @brief CLI command for encrypting plaintext.

#include <acs/cli/command_parser.h>

namespace acs {

/// @brief Encrypts plaintext using a specified cipher.
///
/// Usage: acs encrypt -c <cipher> -t <text> -p <key=value> ...
class EncryptCommand : public Command {
public:
    explicit EncryptCommand(class Registry& reg) : reg_(reg) {}
    std::string name() const override { return "encrypt"; }
    std::string description() const override { return "Encrypt plaintext using a cipher"; }
    int execute(int argc, char* argv[]) override;

private:
    Registry& reg_;
};

} // namespace acs
