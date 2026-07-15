#include <gtest/gtest.h>
#include <acs/crypto/ciphers/caesar.h>
#include <acs/crypto/ciphers/affine.h>
#include <acs/crypto/ciphers/vigenere.h>
#include <acs/crypto/ciphers/atbash.h>
#include <acs/crypto/ciphers/railfence.h>
#include <acs/crypto/ciphers/morse.h>
#include <acs/crypto/ciphers/baconian.h>

using namespace acs;

class RoundTripTest : public ::testing::TestWithParam<std::string> {};

TEST_P(RoundTripTest, CaesarDecrypt) {
    std::string text = GetParam();
    EXPECT_EQ(CaesarCipher::decrypt_text(CaesarCipher::encrypt_text(text, 7), 7), text);
}

TEST_P(RoundTripTest, AffineDecrypt) {
    std::string text = GetParam();
    EXPECT_EQ(AffineCipher::decrypt_text(AffineCipher::encrypt_text(text, 5, 8), 5, 8), text);
}

TEST_P(RoundTripTest, VigenereDecrypt) {
    std::string text = GetParam();
    EXPECT_EQ(VigenereCipher::decrypt_text(VigenereCipher::encrypt_text(text, "KEY"), "KEY"), text);
}

TEST_P(RoundTripTest, AtbashInverse) {
    std::string text = GetParam();
    EXPECT_EQ(AtbashCipher::transform(AtbashCipher::transform(text)), text);
}

TEST_P(RoundTripTest, RailFenceDecrypt) {
    std::string text = GetParam();
    EXPECT_EQ(RailFenceCipher::decrypt_text(RailFenceCipher::encrypt_text(text, 3), 3), text);
}

TEST_P(RoundTripTest, MorseDecrypt) {
    std::string text = GetParam();
    EXPECT_EQ(MorseCipher::decrypt_text(MorseCipher::encrypt_text(text)), text);
}

TEST_P(RoundTripTest, BaconianDecrypt) {
    std::string text = GetParam();
    // Baconian only handles letters, so strip spaces for comparison
    std::string stripped;
    for (char ch : text) if (std::isalpha(static_cast<unsigned char>(ch))) stripped += std::toupper(static_cast<unsigned char>(ch));
    EXPECT_EQ(BaconianCipher::decrypt_text(BaconianCipher::encrypt_text(text)), stripped);
}

INSTANTIATE_TEST_SUITE_P(
    CommonTexts,
    RoundTripTest,
    ::testing::Values(
        "HELLO",
        "WORLD",
        "THE QUICK BROWN FOX",
        "CRYPTOGRAPHY"
    )
);
