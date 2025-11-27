#pragma once

#include <string>
#include <set>
#include <vector>
#include <filesystem>

class Tokenizer {
public:
    /**
     * Reads a file and cleans the text (removes punctuation, converts to lowercase)
     * @param filePath Path to the file to read
     * @return Cleaned text as a string
     */
    static std::string readFile(const std::filesystem::path& filePath);

    /**
     * Generates shingles (n-grams) from text
     * @param text Input text to process
     * @param n Size of the n-grams
     * @return Set of hash values representing the shingles
     */
    static std::set<size_t> generateShingles(const std::string& text, size_t n = 3);

private:
    /**
     * Cleans text by removing punctuation and converting to lowercase
     * @param text Input text to clean
     * @return Cleaned text
     */
    static std::string cleanText(const std::string& text);
};