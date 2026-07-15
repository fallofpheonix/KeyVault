#include <gtest/gtest.h>
#include <acs/crypto/ciphers/baconian.h>

using namespace acs;

TEST(BaconianCipher, EncryptBasic) {
    EXPECT_EQ(BaconianCipher::encrypt_text("A"), "aaaaa");
    EXPECT_EQ(BaconianCipher::encrypt_text("B"), "aaaab");
    EXPECT_EQ(BaconianCipher::encrypt_text("Z"), "bbaab");
}

TEST(BaconianCipher, DecryptBasic) {
    EXPECT_EQ(BaconianCipher::decrypt_text("aaaaa"), "A");
    EXPECT_EQ(BaconianCipher::decrypt_text("aaaab"), "B");
}

TEST(BaconianCipher, RoundTrip) {
    EXPECT_EQ(BaconianCipher::decrypt_text(BaconianCipher::encrypt_text("HELLO")), "HELLO");
}
