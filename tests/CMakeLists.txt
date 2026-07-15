include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

set(ACS_TEST_SOURCES
    unit/crypto/test_caesar.cpp
    unit/crypto/test_affine.cpp
    unit/crypto/test_vigenere.cpp
    unit/crypto/test_xor.cpp
    unit/crypto/test_atbash.cpp
    unit/crypto/test_railfence.cpp
    unit/crypto/test_morse.cpp
    unit/crypto/test_baconian.cpp
    unit/crypto/test_polybius.cpp
    unit/crypto/test_route.cpp
    unit/crypto/test_simple_substitution.cpp
    unit/analysis/test_frequency.cpp
    unit/analysis/test_kasiski.cpp
    unit/analysis/test_friedman.cpp
    unit/ai/test_feature_extractor.cpp
    unit/ai/test_classifier.cpp
    integration/test_encrypt_decrypt_roundtrip.cpp
)

add_executable(acs_tests ${ACS_TEST_SOURCES})

target_link_libraries(acs_tests PRIVATE
    GTest::gtest_main
    acs_core
)

include(GoogleTest)
gtest_discover_tests(acs_tests)
