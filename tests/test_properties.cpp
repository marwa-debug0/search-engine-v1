#include <catch2/catch_test_macros.hpp>
#include <rapidcheck.h>
#include "search_engine/query_engine.hpp"
#include "search_engine/tfidf_scorer.hpp"
#include "search_engine/text_processor.hpp"

#include <cmath>

#include "search_engine/posting_list_ops.hpp"

#include <algorithm>
#include <vector>

TEST_CASE("Posting list intersection is commutative") {
    rc::check("A intersection B equals B intersection A",
        [](std::vector<int> a, std::vector<int> b) {
            auto normalize = [](std::vector<int> &values) {
                std::sort(values.begin(), values.end());
                values.erase(
                    std::unique(values.begin(), values.end()),
                    values.end()
                );
            };

            normalize(a);
            normalize(b);

            RC_ASSERT(
                intersect_posting_lists(a, b) ==
                intersect_posting_lists(b, a)
            );
        }
    );
}

TEST_CASE("Boolean query operations satisfy their properties") {
    InvertedIndex index;

    index.add_document({1, "First", "alpha beta"});
    index.add_document({2, "Second", "alpha gamma"});
    index.add_document({3, "Third", "beta gamma"});
    index.add_document({4, "Fourth", "alpha beta gamma"});

    const std::vector<std::string> terms = {
        "alpha", "beta", "gamma"
    };

    rc::check("AND is commutative",
        [&](int a, int b) {
            const auto &first = terms[static_cast<unsigned int>(a) % terms.size()];
            const auto &second = terms[static_cast<unsigned int>(b) % terms.size()];

            RC_ASSERT(
                execute_boolean_query(first + " AND " + second, index) ==
                execute_boolean_query(second + " AND " + first, index)
            );
        }
    );

    rc::check("OR is commutative",
        [&](int a, int b) {
            const auto &first = terms[static_cast<unsigned int>(a) % terms.size()];
            const auto &second = terms[static_cast<unsigned int>(b) % terms.size()];

            RC_ASSERT(
                execute_boolean_query(first + " OR " + second, index) ==
                execute_boolean_query(second + " OR " + first, index)
            );
        }
    );

    rc::check("AND is idempotent",
        [&](int a) {
            const auto &term = terms[static_cast<unsigned int>(a) % terms.size()];

            RC_ASSERT(
                execute_boolean_query(term + " AND " + term, index) ==
                execute_boolean_query(term, index)
            );
        }
    );

    rc::check("OR is idempotent",
        [&](int a) {
            const auto &term = terms[static_cast<unsigned int>(a) % terms.size()];

            RC_ASSERT(
                execute_boolean_query(term + " OR " + term, index) ==
                execute_boolean_query(term, index)
            );
        }
    );

    rc::check("Double NOT returns the original result",
        [&](int a) {
            const auto &term = terms[static_cast<unsigned int>(a) % terms.size()];

            RC_ASSERT(
                execute_boolean_query("NOT NOT " + term, index) ==
                execute_boolean_query(term, index)
            );
        }
    );
}

TEST_CASE("TF-IDF results satisfy their properties") {
    InvertedIndex index;

    index.add_document({1, "First", "computer computer science"});
    index.add_document({2, "Second", "computer programming"});
    index.add_document({3, "Third", "music theory"});
    index.add_document({4, "Fourth", "computer science programming"});
    index.add_document({5, "Fifth", "music computer"});

    TextProcessor processor;
    TfidfScorer scorer(index);

    const std::vector<std::string> terms = {
        "computer", "science", "programming", "music"
    };

    rc::check("Scores are finite and within cosine similarity bounds",
        [&](unsigned int a) {
            const auto &term = terms[a % terms.size()];
            const auto query = processor.process(term);

            const auto results = scorer.search(query, 10);

            for (const auto &result : results) {
                RC_ASSERT(std::isfinite(result.score));
                RC_ASSERT(result.score >= 0.0);
                RC_ASSERT(result.score <= 1.0000001);
            }
        }
    );

    rc::check("Results are ordered by descending score",
        [&](unsigned int a) {
            const auto &term = terms[a % terms.size()];
            const auto query = processor.process(term);

            const auto results = scorer.search(query, 10);

            for (std::size_t i = 1; i < results.size(); ++i) {
                RC_ASSERT(results[i - 1].score >= results[i].score);

                if (results[i - 1].score == results[i].score) {
                    RC_ASSERT(
                        results[i - 1].document_id <
                        results[i].document_id
                    );
                }
            }
        }
    );

    rc::check("Top-k never returns more than k results",
        [&](unsigned int a, unsigned int k) {
            const auto &term = terms[a % terms.size()];
            const auto query = processor.process(term);
            const std::size_t top_k = k % 7;

            const auto results = scorer.search(query, top_k);

            RC_ASSERT(results.size() <= top_k);
        }
    );

    rc::check("Repeated searches return identical results",
        [&](unsigned int a) {
            const auto &term = terms[a % terms.size()];
            const auto query = processor.process(term);

            const auto first = scorer.search(query, 10);
            const auto second = scorer.search(query, 10);

            RC_ASSERT(first.size() == second.size());

            for (std::size_t i = 0; i < first.size(); ++i) {
                RC_ASSERT(first[i].document_id == second[i].document_id);
                RC_ASSERT(first[i].score == second[i].score);
            }
        }
    );
}
