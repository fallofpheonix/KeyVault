set(ACS_LIB_SOURCES
    core/registry.cpp

    crypto/caesar.cpp
    crypto/affine.cpp
    crypto/vigenere.cpp
    crypto/xor_cipher.cpp
    crypto/atbash.cpp
    crypto/railfence.cpp
    crypto/morse.cpp
    crypto/baconian.cpp
    crypto/polybius.cpp
    crypto/route.cpp
    crypto/simple_substitution.cpp

    analysis/frequency.cpp
    analysis/kasiski.cpp
    analysis/friedman.cpp

    ai/feature_extractor.cpp
    ai/classifier.cpp

    benchmark/benchmark_suite.cpp

    visualization/cipher_visualizer.cpp
)

set(ACS_CLI_SOURCES
    cli/main.cpp
    cli/command_parser.cpp
    cli/commands/encrypt_cmd.cpp
    cli/commands/decrypt_cmd.cpp
    cli/commands/analyze_cmd.cpp
    cli/commands/detect_cmd.cpp
    cli/commands/benchmark_cmd.cpp
    cli/commands/visualize_cmd.cpp
    cli/commands/list_cmd.cpp
)

# Static library for core (reusable by tests)
add_library(acs_core STATIC ${ACS_LIB_SOURCES})
target_include_directories(acs_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(acs_core PUBLIC nlohmann_json::nlohmann_json)
target_compile_features(acs_core PUBLIC cxx_std_20)

# CLI executable
add_executable(acs ${ACS_CLI_SOURCES})
target_link_libraries(acs PRIVATE acs_core CLI11::CLI11)
target_compile_features(acs PRIVATE cxx_std_20)
