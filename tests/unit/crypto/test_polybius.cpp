#include <gtest/gtest.h>
#include <acs/crypto/ciphers/polybius.h>

using namespace acs;

TEST(PolybiusCipher, EncryptBasic) {
    std::array<int, 5> key = {1, 2, 3, 4, 5};
    EXPECT_EQ(PolybiusCipher::encrypt_text("HELLO", key), "2315313134");
}

TEST(PolybiusCipher, RoundTrip) {
    std::array<int, 5> key = {1, 2, 3, 4, 5};
    EXPECT_EQ(PolybiusCipher::decrypt_text(PolybiusCipher::encrypt_text("HELLO", key), key), "HELLO");
}

TEST(PolybiusCipher, WithSpaces) {
    std::array<int, 5> key = {1, 2, 3, 4, 5};
    EXPECT_EQ(PolybiusCipher::encrypt_text("HI JO", key), "2324 2434");
}
