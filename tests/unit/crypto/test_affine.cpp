#include <gtest/gtest.h>
#include <acs/crypto/ciphers/affine.h>

using namespace acs;

TEST(AffineCipher, EncryptBasic) {
    EXPECT_EQ(AffineCipher::encrypt_text("HELLO", 5, 8), "RCLLA");
    EXPECT_EQ(AffineCipher::encrypt_text("HELLO", 1, 0), "HELLO");
}

TEST(AffineCipher, DecryptBasic) {
    EXPECT_EQ(AffineCipher::decrypt_text("RCLLA", 5, 8), "HELLO");
    EXPECT_EQ(AffineCipher::decrypt_text("HELLO", 1, 0), "HELLO");
}

TEST(AffineCipher, RoundTrip) {
    std::string original = "HELLO WORLD";
    EXPECT_EQ(AffineCipher::decrypt_text(AffineCipher::encrypt_text(original, 5, 8), 5, 8),
              "HELLO WORLD");
    EXPECT_EQ(AffineCipher::decrypt_text(AffineCipher::encrypt_text(original, 7, 3), 7, 3),
              original);
}

TEST(AffineCipher, InvalidKey) {
    EXPECT_THROW(AffineCipher::encrypt_text("HELLO", 2, 0), std::invalid_argument);
    EXPECT_THROW(AffineCipher::encrypt_text("HELLO", 4, 0), std::invalid_argument);
    EXPECT_THROW(AffineCipher::encrypt_text("HELLO", 13, 0), std::invalid_argument);
}

TEST(AffineCipher, ModInverse) {
    EXPECT_EQ(AffineCipher::mod_inverse(5), 21);
    EXPECT_EQ(AffineCipher::mod_inverse(1), 1);
    EXPECT_EQ(AffineCipher::mod_inverse(7), 15);
    EXPECT_EQ(AffineCipher::mod_inverse(3), 9);
}
