#include <gtest/gtest.h>
#include <acs/ai/classifier.h>
#include <acs/ai/feature_extractor.h>

using namespace acs;

TEST(CipherClassifier, ClassifyHighIC) {
    FeatureExtractor ext;
    CipherClassifier classifier;

    // English text has high IC -> should suggest monoalphabetic
    auto features = ext.extract("THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG");
    auto pred = classifier.classify(features);

    EXPECT_FALSE(pred.cipher_name.empty());
    EXPECT_GT(pred.confidence, 0.0);
    EXPECT_FALSE(pred.all_confidences.empty());
}

TEST(CipherClassifier, HasReasoning) {
    FeatureExtractor ext;
    CipherClassifier classifier;

    auto features = ext.extract("AAAA BBBB CCCC");
    auto pred = classifier.classify(features);

    EXPECT_FALSE(pred.reasoning.empty());
}
