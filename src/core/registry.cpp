#include <acs/core/registry.h>
#include <acs/crypto/ciphers/caesar.h>
#include <acs/crypto/ciphers/affine.h>
#include <acs/crypto/ciphers/vigenere.h>
#include <acs/crypto/ciphers/xor_cipher.h>
#include <acs/crypto/ciphers/atbash.h>
#include <acs/crypto/ciphers/railfence.h>
#include <acs/crypto/ciphers/morse.h>
#include <acs/crypto/ciphers/baconian.h>
#include <acs/crypto/ciphers/polybius.h>
#include <acs/crypto/ciphers/route.h>
#include <acs/crypto/ciphers/simple_substitution.h>
#include <algorithm>

namespace acs {

Registry& Registry::instance() {
    static Registry reg;
    return reg;
}

void Registry::register_cipher(const std::string& name, std::shared_ptr<ICipher> cipher) {
    ciphers_[name] = std::move(cipher);
}

std::shared_ptr<ICipher> Registry::get_cipher(const std::string& name) const {
    auto it = ciphers_.find(name);
    if (it != ciphers_.end()) return it->second;
    return nullptr;
}

std::vector<CipherInfo> Registry::list_ciphers() const {
    std::vector<CipherInfo> result;
    for (const auto& [name, cipher] : ciphers_) {
        result.push_back(cipher->info());
    }
    return result;
}

std::vector<std::string> Registry::cipher_names() const {
    std::vector<std::string> names;
    for (const auto& [name, _] : ciphers_) {
        names.push_back(name);
    }
    std::sort(names.begin(), names.end());
    return names;
}

bool Registry::has_cipher(const std::string& name) const {
    return ciphers_.count(name) > 0;
}

void Registry::register_all_ciphers() {
    register_cipher("caesar", std::make_shared<CaesarCipher>());
    register_cipher("affine", std::make_shared<AffineCipher>());
    register_cipher("vigenere", std::make_shared<VigenereCipher>());
    register_cipher("xor", std::make_shared<XORCipher>());
    register_cipher("atbash", std::make_shared<AtbashCipher>());
    register_cipher("railfence", std::make_shared<RailFenceCipher>());
    register_cipher("morse", std::make_shared<MorseCipher>());
    register_cipher("baconian", std::make_shared<BaconianCipher>());
    register_cipher("polybius", std::make_shared<PolybiusCipher>());
    register_cipher("route", std::make_shared<RouteCipher>());
    register_cipher("simple_substitution", std::make_shared<SimpleSubstitutionCipher>());
}

} // namespace acs
