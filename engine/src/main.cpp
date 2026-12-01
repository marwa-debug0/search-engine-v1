
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "search_engine/inverted_index.hpp"
#include "search_engine/jsonl_loader.hpp"
#include "search_engine/query_engine.hpp"
#include "search_engine/query_tokenizer.hpp"
#include "search_engine/text_processor.hpp"
#include "search_engine/tfidf_scorer.hpp"

bool contains_boolean_operator(const std::vector<QueryToken> &tokens) {
    for (const auto &token : tokens) {
        if (token.type == QueryTokenType::And ||
            token.type == QueryTokenType::Or ||
            token.type == QueryTokenType::Not) {
            return true;
        }
    }

    return false;
}

int main() {
    try {
        const auto documents = load_documents_jsonl("data/wiki.jsonl");

        InvertedIndex index;
        std::unordered_map<int, const Document *> documents_by_id;

        // Build the index and keep documents accessible by ID.
        for (const auto &document : documents) {
            index.add_document(document);
            documents_by_id.emplace(document.id, &document);
        }

        TextProcessor processor;
        TfidfScorer scorer(index);

        std::cout << "Search Engine ready! Loaded "
                  << documents.size() << " documents.\n"
                  << "Type :help for commands.\n";

        std::string input;

        while (true) {
            std::cout << "\nsearch> ";

            if (!std::getline(std::cin, input)) {
                break;
            }

            if (input.empty()) {
                continue;
            }

            if (input == ":exit" || input == "exit") {
                break;
            }

            if (input == ":help") {
                std::cout
                    << "\nSearch anything to get ranked results.\n"
                    << "Use AND, OR, NOT and parentheses for Boolean filtering.\n"
                    << ":help  Show this help.\n"
                    << ":exit  Exit the search engine.\n";
                continue;
            }

            try {
                const auto tokens = tokenize_query(input);
                const bool has_boolean_operator =
                    contains_boolean_operator(tokens);

                std::vector<std::string> query_terms;

                // Keep only terms, excluding Boolean operators and parentheses.
                for (const auto &token : tokens) {
                    if (token.type == QueryTokenType::Term) {
                        const auto processed = processor.process(token.value);

                        query_terms.insert(
                            query_terms.end(),
                            processed.begin(),
                            processed.end()
                        );
                    }
                }

                std::vector<int> candidates;

                if (has_boolean_operator) {
                    candidates = execute_boolean_query(input, index);
                } else {
                    candidates = index.get_all_document_ids();
                }

                const auto results = scorer.search(
                    query_terms,
                    10,
                    &candidates
                );

                std::cout << results.size() << " results found.\n";

                for (const auto &result : results) {
                    const auto *document =
                        documents_by_id.at(result.document_id);

                    std::cout << "\n[" << result.document_id << "] "
                              << document->title
                              << " (score: " << result.score << ")\n"
                              << document->url << '\n';
                }
            }
            catch (const std::exception &error) {
                std::cerr << "Query error: " << error.what() << '\n';
            }
        }
    }
    catch (const std::exception &error) {
        std::cerr << "Startup error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
