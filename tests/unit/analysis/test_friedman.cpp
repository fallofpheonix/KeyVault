#include <gtest/gtest.h>
#include <acs/analysis/friedman.h>

using namespace acs;

TEST(FriedmanAnalyzer, IndexOfCoincidence) {
    FriedmanAnalyzer fa;
    double ic = fa.index_of_coincidence("AAAA");
    EXPECT_DOUBLE_EQ(ic, 1.0);
}

TEST(FriedmanAnalyzer, EstimateKeyLength) {
    FriedmanAnalyzer fa;
    double est = fa.friedman_estimate("AAAA BBBB CCCC DDDD EEEE");
    EXPECT_GE(est, 0.0);
}
