#include "Tokenizer.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <functional>

std::string Tokenizer::readFile(const std::filesystem::path& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string Tokenizer::cleanText(const std::string& text) {
    std::string cleaned;
    cleaned.reserve(text.length());
    
    for (char c : text) {
        if (std::isalnum(c)) {
            cleaned += std::tolower(c);
        } else if (std::isspace(c)) {
            // Convert all whitespace to single spaces
            if (cleaned.empty() || cleaned.back() != ' ') {
                cleaned += ' ';
            }
        }
        // Skip punctuation and other non-alphanumeric characters
    }
    
    // Remove leading/trailing spaces
    size_t start = cleaned.find_first_not_of(' ');
    if (start == std::string::npos) {
        return "";
    }
    
    size_t end = cleaned.find_last_not_of(' ');
    return cleaned.substr(start, end - start + 1);
}

std::set<size_t> Tokenizer::generateShingles(const std::string& text, size_t n) {
    std::set<size_t> shingles;
    std::string cleanedText = cleanText(text);
    
    if (cleanedText.length() < n) {
        return shingles;
    }
    
    std::hash<std::string> hasher;
    
    for (size_t i = 0; i <= cleanedText.length() - n; ++i) {
        std::string shingle = cleanedText.substr(i, n);
        shingles.insert(hasher(shingle));
    }
    
    return shingles;
}