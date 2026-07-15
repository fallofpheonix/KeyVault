#include <gtest/gtest.h>
#include <acs/crypto/ciphers/atbash.h>

using namespace acs;

TEST(AtbashCipher, TransformBasic) {
    EXPECT_EQ(AtbashCipher::transform("HELLO"), "SVOOL");
    EXPECT_EQ(AtbashCipher::transform("ABC"), "ZYX");
}

TEST(AtbashCipher, InverseProperty) {
    std::string original = "HELLO WORLD";
    EXPECT_EQ(AtbashCipher::transform(AtbashCipher::transform(original)), original);
}

TEST(AtbashCipher, PreservesNonAlpha) {
    EXPECT_EQ(AtbashCipher::transform("Hello, World!"), "Svool, Dliow!");
}
