#pragma once

/// @file registry.h
/// @brief Singleton registry for cipher lookup and management.

#include "icipher.h"
#include <memory>
#include <unordered_map>
#include <vector>
#include <string>

namespace acs {

/// @brief Singleton registry that manages all available cipher implementations.
///
/// Provides a central lookup mechanism for cipher discovery and instantiation.
/// Call register_all_ciphers() to populate with built-in ciphers.
///
/// Example:
/// @code
///   Registry& reg = Registry::instance();
///   reg.register_all_ciphers();
///   auto cipher = reg.get_cipher("caesar");
/// @endcode
class Registry {
public:
    /// @brief Gets the singleton instance.
    static Registry& instance();

    /// @brief Registers a cipher by name.
    /// @param name Unique cipher identifier.
    /// @param cipher The cipher implementation.
    void register_cipher(const std::string& name, std::shared_ptr<ICipher> cipher);

    /// @brief Retrieves a cipher by name.
    /// @param name The cipher name.
    /// @return Shared pointer to the cipher, or nullptr if not found.
    std::shared_ptr<ICipher> get_cipher(const std::string& name) const;

    /// @brief Lists metadata for all registered ciphers.
    std::vector<CipherInfo> list_ciphers() const;

    /// @brief Returns all registered cipher names.
    std::vector<std::string> cipher_names() const;

    /// @brief Checks if a cipher is registered.
    bool has_cipher(const std::string& name) const;

    /// @brief Registers all built-in cipher implementations.
    void register_all_ciphers();

private:
    Registry() = default;
    std::unordered_map<std::string, std::shared_ptr<ICipher>> ciphers_;
};

} // namespace acs
