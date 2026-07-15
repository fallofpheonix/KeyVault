#include <gtest/gtest.h>
#include <acs/crypto/ciphers/route.h>

using namespace acs;

TEST(RouteCipher, EncryptBasic) {
    std::string result = RouteCipher::encrypt_text("HELLO", 2);
    EXPECT_FALSE(result.empty());
}

TEST(RouteCipher, RoundTrip) {
    std::string original = "HELLOWORLD";
    EXPECT_EQ(RouteCipher::decrypt_text(RouteCipher::encrypt_text(original, 3), 3), original);
}

TEST(RouteCipher, InvalidColumns) {
    EXPECT_THROW(RouteCipher::encrypt_text("HELLO", 1), std::invalid_argument);
}
