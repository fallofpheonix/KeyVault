# KeyVault - AI Cryptography Studio

A production-grade cryptographic analysis platform built with modern C++20. Features a modular plugin architecture, AI-powered cipher detection, cryptanalysis engine, benchmarking, and visualization.

## Architecture

```
+------------------+       +------------------+
|    CLI (acs)     |       |    REST API      |
+--------+---------+       +--------+---------+
         |                          |
         +----------+---------------+
                    |
         +----------v-----------+
         |    Core Library      |
         |   (libacs_core.a)    |
         +----------+-----------+
                    |
    +---------------+----------------+
    |               |                |
+---v---+    +-----v-----+    +----v----+
| Crypto|    | Analysis  |    |   AI    |
|Ciphers|    |  Engine   |    | Pipeline|
+-------+    +-----------+    +---------+
```

## Project Structure

```
AI-Cryptography-Studio/
├── include/acs/              # Public API headers
│   ├── core/                 # ICipher, Registry, Result types
│   ├── crypto/ciphers/       # 11 cipher implementations
│   ├── analysis/             # Frequency, Kasiski, Friedman
│   ├── ai/                   # Feature extraction, classifier
│   ├── benchmark/            # Performance profiling
│   ├── visualization/        # ASCII charts, visualizations
│   └── cli/                  # Command-line interface
├── src/                      # Implementation files
│   ├── core/                 # Registry singleton
│   ├── crypto/               # Cipher algorithms
│   ├── analysis/             # Cryptanalysis engines
│   ├── ai/                   # ML pipeline
│   ├── benchmark/            # Benchmarking suite
│   ├── visualization/        # Visualization engine
│   └── cli/                  # CLI commands
├── tests/                    # Unit & integration tests
│   ├── unit/                 # Per-module unit tests
│   └── integration/          # Cross-module round-trip tests
└── CMakeLists.txt
```

## Supported Ciphers

| Cipher | Type | Parameters | Description |
|--------|------|------------|-------------|
| **Caesar** | Classical | `shift` (int) | Shift cipher |
| **Affine** | Classical | `a` (int), `b` (int) | E(x) = (ax + b) mod 26 |
| **Vigenere** | Classical | `key` (string) | Polyalphabetic substitution |
| **XOR** | Classical | `key` (string) | XOR with repeating key |
| **Atbash** | Classical | (none) | Mirror substitution |
| **RailFence** | Classical | `rails` (int) | Zigzag transposition |
| **Morse** | Classical | (none) | Dot-dash encoding |
| **Baconian** | Classical | (none) | 5-bit binary encoding |
| **Polybius** | Classical | `key` (5 ints) | Square substitution |
| **Route** | Classical | `columns` (int) | Spiral transposition |
| **SimpleSubstitution** | Classical | `keyword` (5 chars) | Keyword substitution |

## Features

- **Cryptanalysis Engine**: Frequency analysis, Kasiski examination, Friedman test, chi-square scoring
- **AI Cipher Detection**: Statistical feature extraction with rule-based classification
- **Benchmark Suite**: Micro-benchmarking with P99 latency tracking
- **Visualization**: ASCII frequency charts, encryption process display
- **Professional CLI**: Subcommand interface powered by CLI11
- **82 Unit Tests**: Full coverage of all ciphers and analyzers

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j8
```

No external dependencies required - all are fetched automatically via CMake FetchContent:
- [nlohmann/json](https://github.com/nlohmann/json) - JSON serialization
- [CLI11](https://github.com/CLIUtils/CLI11) - Command-line parsing
- [GoogleTest](https://github.com/google/googletest) - Unit testing

## Usage

### Run Tests

```bash
./build/tests/acs_tests
```

### CLI Commands

```bash
# List all ciphers
./build/src/acs list

# Encrypt
./build/src/acs encrypt -c caesar -t "HELLO WORLD" -p shift=3
# Output: KHOOR ZRUOG

# Decrypt
./build/src/acs decrypt -c caesar -t "KHOOR ZRUOG" -p shift=3
# Output: HELLO WORLD

# Analyze ciphertext
./build/src/acs analyze -t "JXUWMQPHTHJXWNEUJXUDLEQJCJXUM"
# Shows: Frequency Analysis, Kasiski Examination, Friedman Test

# AI cipher detection
./build/src/acs detect -t "JXUWMQPHTHJXWNEUJXUDLEQJCJXUM"
# Shows: Feature extraction, confidence scores, reasoning

# Benchmark all ciphers
./build/src/acs benchmark -a -n 10000

# Benchmark single cipher
./build/src/acs benchmark -c caesar -n 50000

# Visualize encryption process
./build/src/acs visualize -t "HELLO" -c affine -p a=5 -p b=8

# Frequency analysis chart
./build/src/acs visualize -t "THE QUICK BROWN FOX" --freq
```

### Programmatic API

```cpp
#include <acs/core/registry.h>
#include <acs/crypto/ciphers/caesar.h>
#include <iostream>

int main() {
    // Direct usage (no Registry needed)
    auto encrypted = acs::CaesarCipher::encrypt_text("HELLO", 3);
    auto decrypted = acs::CaesarCipher::decrypt_text(encrypted, 3);
    std::cout << decrypted << "\n";  // "HELLO"

    // Via Registry (dynamic dispatch)
    acs::Registry& reg = acs::Registry::instance();
    reg.register_all_ciphers();

    auto cipher = reg.get_cipher("vigenere");
    auto result = cipher->encrypt("HELLO WORLD", {{"key", "SECRET"}});
    if (result.success) {
        std::cout << result.output << "\n";
    }

    // Analysis
    acs::FrequencyAnalyzer fa;
    auto analysis = fa.analyze(result.output);
    std::cout << analysis.interpretation << "\n";

    return 0;
}
```

## How It Works

### AI Cipher Detection Pipeline

```
Ciphertext
     |
     v
Input Validation
     |
     v
Feature Extraction
  - Letter frequencies
  - Entropy
  - Index of Coincidence
  - Chi-Square vs English
  - Friedman estimate
  - Kasiski estimate
  - Unique characters
  - Repeated sequence ratio
     |
     v
Rule-Based Classification
  - High IC (>0.065) -> Monoalphabetic (Caesar, Affine, Atbash)
  - Moderate IC (0.04-0.065) -> Polyalphabetic (Vigenere, Route)
  - Low IC (<0.04) -> Modern (XOR)
     |
     v
Confidence Scoring + Explanation
```

## License

MIT License - see [LICENSE](LICENSE) for details.
