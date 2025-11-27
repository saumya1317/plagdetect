# PlagDetect++ - Advanced Document Similarity & Plagiarism Detector

A high-performance, multi-threaded C++ application that detects similarities between text documents using N-Gram Shingling and Jaccard Similarity algorithms.

## Key Features

- **Multi-threaded Processing**: Custom Thread Pool implementation for concurrent document analysis
- **Efficient N-Gram Shingling**: Memory-optimized text representation using hash-based shingles
- **Accurate Jaccard Similarity**: Mathematical approach for precise similarity measurement
- **Modern C++17**: Leverages latest C++ standards for performance and safety
- **Cross-platform Build**: CMake support for Windows, Linux, and macOS

## Quick Build & Run

### Windows (Visual Studio)
```cmd
cl /std:c++17 /EHsc /O2 /Fe:plagdetect++.exe main.cpp Tokenizer.cpp SimilarityEngine.cpp ThreadPool.cpp
plagdetect++.exe [directory_path]
```

### Linux/macOS (GCC/Clang)
```bash
g++ -std=c++17 -O3 -pthread -o plagdetect++ main.cpp Tokenizer.cpp SimilarityEngine.cpp ThreadPool.cpp
./plagdetect++ [directory_path]
```

## How It Works

1. **Document Processing**: Reads and cleans text files (removes punctuation, normalizes case)
2. **Shingle Generation**: Creates N-grams (3-character sequences) and converts to hash values
3. **Similarity Analysis**: Computes Jaccard Index between all document pairs
4. **Parallel Execution**: Distributes comparisons across multiple CPU cores

## Output Format

- Lists document pairs with >50% similarity
- Shows top 5 most similar document combinations
- Displays similarity percentages for quick assessment

## Core Components

- `Tokenizer.h/cpp`: File I/O and text preprocessing
- `SimilarityEngine.h/cpp`: Jaccard coefficient calculations
- `ThreadPool.h/cpp`: Concurrent task execution framework
- `main.cpp`: Orchestration and result presentation

## Sample Usage

1. Place `.txt` files in a directory (e.g., `./documents`)
2. Run: `plagdetect++ ./documents`
3. View similarity report in console output