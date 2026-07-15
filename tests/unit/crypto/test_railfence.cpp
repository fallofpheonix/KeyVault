#include <gtest/gtest.h>
#include <acs/crypto/ciphers/railfence.h>

using namespace acs;

TEST(RailFenceCipher, EncryptBasic) {
    EXPECT_EQ(RailFenceCipher::encrypt_text("HELLO", 2), "HLOEL");
    EXPECT_EQ(RailFenceCipher::encrypt_text("HELLO", 3), "HOELL");
}

TEST(RailFenceCipher, DecryptBasic) {
    EXPECT_EQ(RailFenceCipher::decrypt_text("HLOEL", 2), "HELLO");
    EXPECT_EQ(RailFenceCipher::decrypt_text("HOELL", 3), "HELLO");
}

TEST(RailFenceCipher, RoundTrip) {
    std::string original = "WEAREDISCOVEREDFLEEATONCE";
    for (int rails = 2; rails <= 5; rails++) {
        EXPECT_EQ(RailFenceCipher::decrypt_text(RailFenceCipher::encrypt_text(original, rails), rails),
                  original);
    }
}

TEST(RailFenceCipher, InvalidRails) {
    EXPECT_THROW(RailFenceCipher::encrypt_text("HELLO", 1), std::invalid_argument);
}
