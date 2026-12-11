
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "search_engine/bm25_scorer.hpp"
#include "search_engine/document.hpp"
#include "search_engine/inverted_index.hpp"
#include "search_engine/jsonl_loader.hpp"
#include "search_engine/text_processor.hpp"

struct BenchmarkQuery {
    std::string id;
    std::string text;
};

// Load queries from a JSONL file.
std::vector<BenchmarkQuery> load_queries_jsonl(
    const std::string &file_path
) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open queries file: " + file_path
        );
    }

    std::vector<BenchmarkQuery> queries;
    std::string line;

    while (std::getline(file, line)) {
        // Ignore empty lines.
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        const auto json = nlohmann::json::parse(line);

        queries.push_back({
            json.at("id").get<std::string>(),
            json.at("text").get<std::string>()
        });
    }

    return queries;
}

int main(int argc, char *argv[]) {
    try {
        if (argc != 3) {
            std::cerr
                << "Usage: ./build/bm25_benchmark "
                << "<corpus.jsonl> <queries.jsonl>\n";
            return 1;
        }

        const std::string corpus_path = argv[1];
        const std::string queries_path = argv[2];

        // Load the dataset.
        const auto documents = load_documents_jsonl(corpus_path);
        const auto queries = load_queries_jsonl(queries_path);

        std::cout << "Dataset loaded successfully.\n"
                  << "Documents: " << documents.size() << '\n'
                  << "Queries: " << queries.size() << '\n';

        // Build the inverted index.
        InvertedIndex index;

        for (const auto &document : documents) {
            index.add_document(document);
        }

        std::cout << "Index built successfully.\n"
                  << "Indexed documents: "
                  << index.get_all_document_ids().size() << '\n'
                  << "Average document length: "
                  << index.get_average_document_length() << '\n';

        // Initialize query preprocessing and BM25.
        TextProcessor processor;
        BM25Scorer scorer(index);

        // Generate a TREC run file.
        const std::string output_path = "bm25_run.txt";
        std::ofstream run_file(output_path);

        if (!run_file.is_open()) {
            throw std::runtime_error(
                "Cannot create run file: " + output_path
            );
        }

        constexpr std::size_t TOP_K = 100;

        std::size_t processed_queries = 0;

        for (const auto &query : queries) {
            // Apply the same text-processing pipeline used by the index.
            const auto processed_terms = processor.process(query.text);

            // Retrieve the top 100 documents for this query.
            const auto results = scorer.search(processed_terms, TOP_K);

            // Write results using the six-column TREC run format:
            // query_id Q0 document_id rank score run_tag
            for (std::size_t rank = 0; rank < results.size(); ++rank) {
                const auto &result = results[rank];

                run_file << query.id << " Q0 "
                         << result.document_id << " "
                         << rank + 1 << " "
                         << std::fixed << std::setprecision(8)
                         << result.score << " "
                         << "bm25\n";
            }

            ++processed_queries;
        }

        run_file.close();

        std::cout << "\nBM25 benchmark completed.\n"
                  << "Queries processed: " << processed_queries << '\n'
                  << "Top results per query: " << TOP_K << '\n'
                  << "Run file: " << output_path << '\n';

    } catch (const std::exception &error) {
        std::cerr << "Benchmark error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
