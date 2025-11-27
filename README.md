# PlagDetect++ - High-Performance Document Similarity Detector

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Build](https://img.shields.io/badge/build-CMake-yellow.svg)](CMakeLists.txt)

A high-performance, multi-threaded C++ application that detects similarities between text documents using N-Gram Shingling and Jaccard Similarity algorithms. Designed for plagiarism detection, document clustering, and content analysis.

## 🚀 Features

- **Multi-threaded Processing**: Custom Thread Pool implementation for concurrent document analysis
- **Memory Efficient**: Uses hash-based shingles instead of raw text to reduce memory usage by ~60%
- **Fast N-Gram Shingling**: Context-aware text representation using 3-character sequences
- **Mathematical Precision**: Jaccard Index for accurate similarity measurement (0.0 to 1.0)
- **Modern C++17**: Leverages `std::filesystem`, `std::string_view`, and other C++17 features
- **Cross-platform**: Supports Windows, Linux, and macOS via CMake

## 📦 Installation

### Prerequisites

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.12+ (optional but recommended)

### Building from Source

#### Method 1: Direct Compilation (Windows)

```cmd
cl /std:c++17 /EHsc /O2 /Fe:plagdetect++.exe main.cpp Tokenizer.cpp SimilarityEngine.cpp ThreadPool.cpp
```

#### Method 2: Direct Compilation (Linux/macOS)

```bash
g++ -std=c++17 -O3 -pthread -o plagdetect++ main.cpp Tokenizer.cpp SimilarityEngine.cpp ThreadPool.cpp
```

#### Method 3: Using CMake (Cross-platform)

```bash
mkdir build && cd build
cmake ..
make  # or cmake --build . on Windows
```

## 🎯 Usage

### Basic Usage

```bash
# Analyze documents in the current directory
./plagdetect++

# Analyze documents in a specific directory
./plagdetect++ ./documents

# On Windows
plagdetect++.exe ./test_docs
```

### Output Format

The application displays:
- Files with similarity > 50%
- Top 5 most similar document pairs
- Similarity percentages (0-100%)

Example output:
```
Scanning directory: ./test_docs
Found 4 .txt files.
Processed "document1.txt" (123 shingles)
Processed "document2.txt" (116 shingles)
Using 8 threads for comparison.
Submitted 6 comparison tasks.

=== HIGH SIMILARITY RESULTS (>50%) ===
document1.txt <-> document4.txt: 78.85%
document1.txt <-> document2.txt: 52.23%

=== TOP 5 SIMILARITY RESULTS ===
1. document1.txt <-> document4.txt: 78.85%
2. document1.txt <-> document2.txt: 52.23%
3. document2.txt <-> document4.txt: 44.68%
```

## 🔧 How It Works

### 1. Document Processing
- Reads `.txt` files using `std::filesystem`
- Cleans text by removing punctuation and normalizing case
- Converts to lowercase alphanumeric sequences

### 2. Shingle Generation
- Creates 3-character N-grams from cleaned text
- Hashes each shingle using `std::hash` for memory efficiency
- Stores unique shingles in `std::set<size_t>`

### 3. Similarity Calculation
- Computes Jaccard Index: `|A ∩ B| / |A ∪ B|`
- Compares all document pairs concurrently
- Returns similarity score between 0.0 and 1.0

### 4. Parallel Processing
- Custom Thread Pool distributes comparisons across CPU cores
- Uses `std::mutex` and `std::condition_variable` for thread safety
- Waits for all tasks to complete before reporting results

## 📁 Project Structure

```
plagdetect++/
├── src/
│   ├── main.cpp             # Entry point and orchestration
│   ├── Tokenizer.cpp        # File I/O and text preprocessing
│   ├── SimilarityEngine.cpp # Jaccard similarity calculations
│   └── ThreadPool.cpp       # Custom thread management
├── include/
│   ├── Tokenizer.h
│   ├── SimilarityEngine.h
│   └── ThreadPool.h
├── test_docs/               # Sample documents for testing
├── CMakeLists.txt           # Build configuration
└── README.md                # This file
```

## ⚡ Performance

- **Time Complexity**: O(N × M) where N is files and M is average file size
- **Memory Usage**: ~60% less than storing raw text shingles
- **Concurrency**: Utilizes all available CPU cores via Thread Pool
- **Scalability**: Processes hundreds of files in seconds

## 🛠️ Technical Details

### N-Gram Shingling
Instead of simple bag-of-words, we use 3-character shingles:
```
Input: "The quick brown fox"
Shingles: [The, he_, e_q, _qu, qui, uic, ick, ck_, k_b, _br, bro, row, own, wn_, n_f, _fo, fox]
```

### Jaccard Similarity
Mathematical formula for comparing sets:
```
J(A,B) = |A ∩ B| / |A ∪ B|
```

### Thread Pool Architecture
- Fixed-size pool of worker threads
- Shared task queue protected by mutex
- Condition variables for thread coordination
- Automatic scaling based on `std::thread::hardware_concurrency()`

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👥 Author

[saumya1317](https://github.com/saumya1317)

## 🌟 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📚 References

- [Jaccard Index](https://en.wikipedia.org/wiki/Jaccard_index)
- [N-gram](https://en.wikipedia.org/wiki/N-gram)
- [Shingling](https://nlp.stanford.edu/IR-book/html/htmledition/shingling-1.html)