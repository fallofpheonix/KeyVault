#include <gtest/gtest.h>
#include <acs/crypto/ciphers/simple_substitution.h>

using namespace acs;

TEST(SimpleSubstitutionCipher, EncryptBasic) {
    std::string result = SimpleSubstitutionCipher::encrypt_text("HELLO", "FLAMES");
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result, "HELLO"); // Should be different
}

TEST(SimpleSubstitutionCipher, RoundTrip) {
    std::string original = "HELLO WORLD";
    std::string keyword = "FLAMES";
    EXPECT_EQ(SimpleSubstitutionCipher::decrypt_text(
                  SimpleSubstitutionCipher::encrypt_text(original, keyword), keyword),
              original);
}
