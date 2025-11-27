#include "Tokenizer.h"
#include "SimilarityEngine.h"
#include "ThreadPool.h"
#include <iostream>
#include <vector>
#include <filesystem>
#include <chrono>
#include <iomanip>

struct FileData {
    std::filesystem::path path;
    std::set<size_t> shingles;
};

struct SimilarityResult {
    std::filesystem::path file1;
    std::filesystem::path file2;
    double similarity;
};

int main(int argc, char* argv[]) {
    // Get directory path from command line argument or use default
    std::string directoryPath = "./test_docs";
    if (argc > 1) {
        directoryPath = argv[1];
    }
    
    // Check if directory exists
    if (!std::filesystem::exists(directoryPath)) {
        std::cerr << "Directory does not exist: " << directoryPath << std::endl;
        return 1;
    }
    
    if (!std::filesystem::is_directory(directoryPath)) {
        std::cerr << "Path is not a directory: " << directoryPath << std::endl;
        return 1;
    }
    
    std::cout << "Scanning directory: " << directoryPath << std::endl;
    
    // Collect all .txt files
    std::vector<std::filesystem::path> txtFiles;
    for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            txtFiles.push_back(entry.path());
        }
    }
    
    if (txtFiles.empty()) {
        std::cout << "No .txt files found in directory." << std::endl;
        return 0;
    }
    
    std::cout << "Found " << txtFiles.size() << " .txt files." << std::endl;
    
    // Read and tokenize all files
    std::vector<FileData> fileData;
    fileData.reserve(txtFiles.size());
    
    for (const auto& filePath : txtFiles) {
        std::string content = Tokenizer::readFile(filePath);
        std::set<size_t> shingles = Tokenizer::generateShingles(content, 3); // 3-grams
        fileData.push_back({filePath, shingles});
        std::cout << "Processed " << filePath.filename() << " (" << shingles.size() << " shingles)" << std::endl;
    }
    
    // Create thread pool with hardware concurrency threads
    size_t numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 4; // Fallback to 4 threads
    
    ThreadPool pool(numThreads);
    std::cout << "Using " << numThreads << " threads for comparison." << std::endl;
    
    // Vector to store similarity results
    std::vector<std::future<SimilarityResult>> futures;
    
    // Submit comparison tasks to thread pool
    size_t totalComparisons = 0;
    for (size_t i = 0; i < fileData.size(); ++i) {
        for (size_t j = i + 1; j < fileData.size(); ++j) {
            auto future = pool.submit([&, i, j]() -> SimilarityResult {
                double similarity = SimilarityEngine::calculateJaccardSimilarity(
                    fileData[i].shingles, fileData[j].shingles);
                return {fileData[i].path, fileData[j].path, similarity};
            });
            
            futures.push_back(std::move(future));
            ++totalComparisons;
        }
    }
    
    std::cout << "Submitted " << totalComparisons << " comparison tasks." << std::endl;
    
    // Wait for all tasks to complete
    pool.waitForCompletion();
    
    // Collect results
    std::vector<SimilarityResult> results;
    results.reserve(futures.size());
    
    for (auto& future : futures) {
        results.push_back(future.get());
    }
    
    // Sort results by similarity (highest first)
    std::sort(results.begin(), results.end(), [](const SimilarityResult& a, const SimilarityResult& b) {
        return a.similarity > b.similarity;
    });
    
    // Display results with similarity > 50%
    std::cout << "\n=== HIGH SIMILARITY RESULTS (>50%) ===" << std::endl;
    bool foundHighSimilarity = false;
    
    for (const auto& result : results) {
        if (result.similarity > 0.5) {
            foundHighSimilarity = true;
            std::cout << std::fixed << std::setprecision(2);
            std::cout << result.file1.filename().string() << " <-> " 
                      << result.file2.filename().string() << ": " 
                      << (result.similarity * 100) << "%" << std::endl;
        }
    }
    
    if (!foundHighSimilarity) {
        std::cout << "No files with similarity > 50% found." << std::endl;
    }
    
    // Display top 5 results regardless of threshold
    std::cout << "\n=== TOP 5 SIMILARITY RESULTS ===" << std::endl;
    size_t displayCount = std::min(size_t(5), results.size());
    for (size_t i = 0; i < displayCount; ++i) {
        const auto& result = results[i];
        std::cout << std::fixed << std::setprecision(2);
        std::cout << (i + 1) << ". " 
                  << result.file1.filename().string() << " <-> " 
                  << result.file2.filename().string() << ": " 
                  << (result.similarity * 100) << "%" << std::endl;
    }
    
    return 0;
}