#pragma once

#include <string>
#include <vector>

#include "../search_engine/inverted_index.hpp"
#include "../search_engine/search_result.hpp"

class BM25Scorer {
public:
    explicit BM25Scorer(
        const InvertedIndex &index,
        double k1 = 1.5,
        double b = 0.75
    );

    std::vector<SearchResult> search(
        const std::vector<std::string> &processed_query_terms,
        std::size_t top_k,
        const std::vector<int> *candidate_ids = nullptr
    );

private:
    const InvertedIndex &index_;
    double k1_;
    double b_;
};
