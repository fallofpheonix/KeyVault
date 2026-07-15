#include <acs/cli/commands/decrypt_cmd.h>
#include <acs/core/registry.h>
#include <iostream>
#include <CLI/CLI.hpp>

namespace acs {

int DecryptCommand::execute(int argc, char* argv[]) {
    CLI::App app{"Decrypt ciphertext"};
    std::string cipher_name, text;
    std::vector<std::string> params;

    app.add_option("-c,--cipher", cipher_name, "Cipher name")->required();
    app.add_option("-t,--text", text, "Ciphertext to decrypt")->required();
    app.add_option("-p,--params", params, "Parameters (key=value)");

    CLI11_PARSE(app, argc, argv);

    auto cipher = reg_.get_cipher(cipher_name);
    if (!cipher) {
        std::cerr << "Unknown cipher: " << cipher_name << "\n";
        return 1;
    }

    std::unordered_map<std::string, std::string> param_map;
    for (const auto& p : params) {
        auto eq = p.find('=');
        if (eq != std::string::npos) {
            param_map[p.substr(0, eq)] = p.substr(eq + 1);
        }
    }

    auto result = cipher->decrypt(text, param_map);
    if (result.success) {
        std::cout << result.output << "\n";
        return 0;
    } else {
        std::cerr << "Error: " << result.error << "\n";
        return 1;
    }
}

} // namespace acs
