#include <gtest/gtest.h>
#include <acs/crypto/ciphers/xor_cipher.h>

using namespace acs;

TEST(XORCipher, RoundTrip) {
    std::string original = "Hello, World!";
    std::string key = "SECRET";
    EXPECT_EQ(XORCipher::decrypt_text(XORCipher::encrypt_text(original, key), key), original);
}

TEST(XORCipher, HexConversion) {
    std::string data = "ABC";
    EXPECT_EQ(XORCipher::to_hex(data), "414243");
    EXPECT_EQ(XORCipher::from_hex("414243"), data);
}

TEST(XORCipher, EmptyKeyThrows) {
    EXPECT_THROW(XORCipher::encrypt_text("HELLO", ""), std::invalid_argument);
}

TEST(XORCipher, InvalidHexThrows) {
    EXPECT_THROW(XORCipher::from_hex("ABC"), std::invalid_argument);
}
