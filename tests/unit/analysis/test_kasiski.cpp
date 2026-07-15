#include <gtest/gtest.h>
#include <acs/analysis/kasiski.h>

using namespace acs;

TEST(KasiskiAnalyzer, RepeatedSequences) {
    KasiskiAnalyzer ka;
    auto seqs = ka.find_repeated_sequences("ABCABCABC");
    EXPECT_FALSE(seqs.empty());
}

TEST(KasiskiAnalyzer, EstimateKeyLength) {
    KasiskiAnalyzer ka;
    int key_len = ka.estimate_key_length("ABCABCABCABC");
    EXPECT_GT(key_len, 0);
}
