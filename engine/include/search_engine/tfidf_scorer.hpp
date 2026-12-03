#pragma once

#include <string>
#include <vector>

#include "../search_engine/inverted_index.hpp"
#include "../search_engine/search_result.hpp"

class TfidfScorer {
public:
    explicit TfidfScorer(const InvertedIndex &index);

    std::vector<SearchResult> search(
        const std::vector<std::string> &processed_query_terms,
        std::size_t top_k,
        const std::vector<int> *candidate_ids = nullptr
    );

private:
    const InvertedIndex &index_;
};
