#include <acs/cli/commands/list_cmd.h>
#include <acs/core/registry.h>
#include <iostream>
#include <iomanip>

namespace acs {

int ListCommand::execute(int argc, char* argv[]) {
    auto ciphers = reg_.list_ciphers();

    std::cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                   AVAILABLE CIPHERS                         ║\n";
    std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
    std::cout << "║ Name              │ Category  │ Parameters                   ║\n";
    std::cout << "╠══════════════════════════════════════════════════════════════╣\n";

    for (const auto& c : ciphers) {
        std::cout << "║ " << std::setw(18) << std::left << c.name << "│ "
                  << std::setw(9) << c.category << "│ ";

        std::string params;
        for (size_t i = 0; i < c.parameters.size(); i++) {
            if (i > 0) params += ", ";
            params += c.parameters[i];
        }
        std::cout << std::setw(29) << std::left << params << "║\n";
    }

    std::cout << "╚══════════════════════════════════════════════════════════════╝\n\n";
    return 0;
}

} // namespace acs
