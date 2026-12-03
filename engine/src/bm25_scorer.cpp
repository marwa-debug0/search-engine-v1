
#include "../include/search_engine/bm25_scorer.hpp"

#include <algorithm>
#include <cmath>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>

BM25Scorer::BM25Scorer(
    const InvertedIndex &index,
    double k1,
    double b
)
    : index_(index), k1_(k1), b_(b) {

    if (!std::isfinite(k1_) || k1_ <= 0.0) {
        throw std::invalid_argument("BM25 k1 must be positive and finite");
    }

    if (!std::isfinite(b_) || b_ < 0.0 || b_ > 1.0) {
        throw std::invalid_argument("BM25 b must be between 0 and 1");
    }
}

std::vector<SearchResult> BM25Scorer::search(
    const std::vector<std::string> &processed_query_terms,
    std::size_t top_k,
    const std::vector<int> *candidate_ids
) {
    if (top_k == 0 || processed_query_terms.empty()) {
        return {};
    }

    if (candidate_ids != nullptr && candidate_ids->empty()) {
        return {};
    }

    const double total_documents =
        static_cast<double>(index_.get_all_document_ids().size());

    if (total_documents == 0.0) {
        return {};
    }

    const double average_document_length =
        index_.get_average_document_length();

    if (average_document_length == 0.0) {
        return {};
    }

    std::unordered_set<int> allowed_documents;

    if (candidate_ids != nullptr) {
        allowed_documents.insert(
            candidate_ids->begin(),
            candidate_ids->end()
        );
    }

    // Count repeated query terms.
    std::unordered_map<std::string, int> query_frequencies;

    for (const std::string &term : processed_query_terms) {
        ++query_frequencies[term];
    }

    std::unordered_map<int, double> document_scores;

    for (const auto &[term, query_frequency] : query_frequencies) {
        const PostingList &postings =
            index_.get_postings_for_processed_term(term);

        if (postings.empty()) {
            continue;
        }

        const double document_frequency =
            static_cast<double>(postings.size());

        // Positive Robertson-style BM25 IDF variant.
        const double idf = std::log(
            1.0 + (total_documents - document_frequency + 0.5) /
                      (document_frequency + 0.5)
        );

        for (const Posting &posting : postings) {
            const int document_id = posting.document_id;

            if (candidate_ids != nullptr &&
                allowed_documents.find(document_id) ==
                    allowed_documents.end()) {
                continue;
            }

            const double tf =
                static_cast<double>(posting.term_frequency);

            const double document_length =
                static_cast<double>(
                    index_.get_document_length(document_id)
                );

            const double length_normalization =
                1.0 - b_ +
                b_ * (document_length / average_document_length);

            const double denominator =
                tf + k1_ * length_normalization;

            const double term_score =
                idf * (tf * (k1_ + 1.0)) / denominator;

            document_scores[document_id] += term_score;
        }
    }

    // Keep only the top-k results.
    struct MinScoreFirst {
        bool operator()(
            const SearchResult &a,
            const SearchResult &b
        ) const {
            if (a.score != b.score) {
                return a.score > b.score;
            }

            return a.document_id < b.document_id;
        }
    };

    std::priority_queue<
        SearchResult,
        std::vector<SearchResult>,
        MinScoreFirst
    > top_results;

    for (const auto &[document_id, score] : document_scores) {
        top_results.push({document_id, score});

        if (top_results.size() > top_k) {
            top_results.pop();
        }
    }

    std::vector<SearchResult> results;

    while (!top_results.empty()) {
        results.push_back(top_results.top());
        top_results.pop();
    }

    std::sort(
        results.begin(),
        results.end(),
        [](const SearchResult &a, const SearchResult &b) {
            if (a.score != b.score) {
                return a.score > b.score;
            }

            return a.document_id < b.document_id;
        }
    );

    return results;
}
