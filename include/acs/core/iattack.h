#pragma once

/// @file iattack.h
/// @brief Abstract interface for cryptanalysis attacks.

#include "result.h"
#include "icipher.h"
#include <string>

namespace acs {

/// @brief Abstract base class for cryptanalysis attacks.
///
/// Attacks attempt to break a cipher by brute force, dictionary lookup,
/// or other methods, returning the recovered key and plaintext.
class IAttack {
public:
    virtual ~IAttack() = default;

    /// @brief Returns the name of this attack method.
    virtual std::string name() const = 0;

    /// @brief Executes the attack against the given ciphertext.
    /// @param ciphertext The ciphertext to attack.
    /// @param target_cipher Metadata about the target cipher.
    /// @return AttackResult with recovered key/plaintext and confidence.
    virtual AttackResult execute(
        const std::string& ciphertext,
        const CipherInfo& target_cipher
    ) = 0;
};

} // namespace acs
