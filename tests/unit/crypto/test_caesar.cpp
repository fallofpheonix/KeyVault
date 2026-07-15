#include <gtest/gtest.h>
#include <acs/crypto/ciphers/caesar.h>

using namespace acs;

TEST(CaesarCipher, EncryptBasic) {
    EXPECT_EQ(CaesarCipher::encrypt_text("HELLO", 3), "KHOOR");
    EXPECT_EQ(CaesarCipher::encrypt_text("HELLO", 0), "HELLO");
    EXPECT_EQ(CaesarCipher::encrypt_text("HELLO", 26), "HELLO");
}

TEST(CaesarCipher, EncryptWrapAround) {
    EXPECT_EQ(CaesarCipher::encrypt_text("XYZ", 3), "ABC");
    EXPECT_EQ(CaesarCipher::encrypt_text("xyz", 3), "abc");
}

TEST(CaesarCipher, DecryptBasic) {
    EXPECT_EQ(CaesarCipher::decrypt_text("KHOOR", 3), "HELLO");
    EXPECT_EQ(CaesarCipher::decrypt_text("KHOOR", 0), "KHOOR");
}

TEST(CaesarCipher, RoundTrip) {
    std::string original = "Hello, World! 123";
    for (int shift = 0; shift < 26; shift++) {
        EXPECT_EQ(CaesarCipher::decrypt_text(CaesarCipher::encrypt_text(original, shift), shift),
                  original);
    }
}

TEST(CaesarCipher, PreservesNonAlpha) {
    EXPECT_EQ(CaesarCipher::encrypt_text("Hello, World!", 3), "Khoor, Zruog!");
}

TEST(CaesarCipher, NegativeShift) {
    EXPECT_EQ(CaesarCipher::encrypt_text("HELLO", -3), "EBIIL");
}
