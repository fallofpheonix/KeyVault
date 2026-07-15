#include <gtest/gtest.h>
#include <acs/crypto/ciphers/morse.h>

using namespace acs;

TEST(MorseCipher, EncryptBasic) {
    EXPECT_EQ(MorseCipher::encrypt_text("SOS"), "... --- ...");
}

TEST(MorseCipher, RoundTrip) {
    std::string original = "HELLO WORLD";
    EXPECT_EQ(MorseCipher::decrypt_text(MorseCipher::encrypt_text(original)), original);
}

TEST(MorseCipher, Numbers) {
    std::string morse = MorseCipher::encrypt_text("123");
    EXPECT_FALSE(morse.empty());
}
