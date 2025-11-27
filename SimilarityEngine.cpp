#include "SimilarityEngine.h"
#include <algorithm>
#include <iterator>

double SimilarityEngine::calculateJaccardSimilarity(const std::set<size_t>& setA, const std::set<size_t>& setB) {
    // Handle edge cases
    if (setA.empty() && setB.empty()) {
        return 1.0; // Both sets are empty, considered identical
    }
    
    if (setA.empty() || setB.empty()) {
        return 0.0; // One set is empty, no similarity
    }
    
    // Calculate intersection
    std::set<size_t> intersection;
    std::set_intersection(setA.begin(), setA.end(),
                         setB.begin(), setB.end(),
                         std::inserter(intersection, intersection.begin()));
    
    // Calculate union
    std::set<size_t> unionSet;
    std::set_union(setA.begin(), setA.end(),
                   setB.begin(), setB.end(),
                   std::inserter(unionSet, unionSet.begin()));
    
    // Calculate Jaccard similarity
    if (unionSet.empty()) {
        return 0.0;
    }
    
    return static_cast<double>(intersection.size()) / static_cast<double>(unionSet.size());
}