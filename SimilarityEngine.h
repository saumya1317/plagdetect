#pragma once

#include <set>

class SimilarityEngine {
public:
    /**
     * Calculates Jaccard similarity between two sets of shingles
     * @param setA First set of shingles
     * @param setB Second set of shingles
     * @return Similarity score between 0.0 and 1.0
     */
    static double calculateJaccardSimilarity(const std::set<size_t>& setA, const std::set<size_t>& setB);
};