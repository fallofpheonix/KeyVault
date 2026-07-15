#include <gtest/gtest.h>
#include <acs/ai/feature_extractor.h>

using namespace acs;

TEST(FeatureExtractor, Extract) {
    FeatureExtractor ext;
    auto features = ext.extract("THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG");

    EXPECT_GT(features.entropy, 0.0);
    EXPECT_GT(features.index_of_coincidence, 0.0);
    EXPECT_GT(features.unique_chars, 0);
}

TEST(FeatureExtractor, ToVector) {
    FeatureExtractor ext;
    auto features = ext.extract("HELLO WORLD");
    auto vec = ext.to_vector(features);

    EXPECT_EQ(vec.size(), FeatureExtractor::FEATURE_COUNT);
}
