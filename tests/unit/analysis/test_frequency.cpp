#include <gtest/gtest.h>
#include <acs/analysis/frequency.h>

using namespace acs;

TEST(FrequencyAnalyzer, LetterFrequencies) {
    FrequencyAnalyzer fa;
    auto freq = fa.letter_frequencies("AAAA");
    EXPECT_DOUBLE_EQ(freq[0], 100.0); // A = 100%
    for (int i = 1; i < 26; i++) {
        EXPECT_DOUBLE_EQ(freq[i], 0.0);
    }
}

TEST(FrequencyAnalyzer, Entropy) {
    FrequencyAnalyzer fa;
    double ent = fa.entropy("AAAA");
    EXPECT_NEAR(ent, 0.0, 0.01);

    ent = fa.entropy("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    EXPECT_GT(ent, 4.0);
}

TEST(FrequencyAnalyzer, IndexOfCoincidence) {
    FrequencyAnalyzer fa;
    double ic = fa.index_of_coincidence("AAAA");
    EXPECT_DOUBLE_EQ(ic, 1.0);
}

TEST(FrequencyAnalyzer, ChiSquare) {
    FrequencyAnalyzer fa;
    double chi = fa.chi_square_score("THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG");
    EXPECT_GT(chi, 0.0);
}
