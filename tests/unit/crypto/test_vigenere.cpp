#include <gtest/gtest.h>
#include <acs/crypto/ciphers/vigenere.h>

using namespace acs;

TEST(VigenereCipher, EncryptBasic) {
    EXPECT_EQ(VigenereCipher::encrypt_text("HELLO", "KEY"), "RIJVS");
}

TEST(VigenereCipher, DecryptBasic) {
    EXPECT_EQ(VigenereCipher::decrypt_text("RIJVS", "KEY"), "HELLO");
}

TEST(VigenereCipher, RoundTrip) {
    std::string original = "HELLO WORLD";
    std::string key = "SECRET";
    EXPECT_EQ(VigenereCipher::decrypt_text(VigenereCipher::encrypt_text(original, key), key),
              original);
}

TEST(VigenereCipher, PreservesNonAlpha) {
    EXPECT_EQ(VigenereCipher::encrypt_text("Hello, World!", "KEY"), "Rijvs, Uyvjn!");
}

TEST(VigenereCipher, EmptyKeyThrows) {
    EXPECT_THROW(VigenereCipher::encrypt_text("HELLO", ""), std::invalid_argument);
}

TEST(VigenereCipher, NonAlphaKeyThrows) {
    EXPECT_THROW(VigenereCipher::encrypt_text("HELLO", "KEY123"), std::invalid_argument);
}
