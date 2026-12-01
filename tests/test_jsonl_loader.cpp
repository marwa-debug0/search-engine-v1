#include <catch2/catch_test_macros.hpp>

#include "search_engine/jsonl_loader.hpp"
#include "search_engine/inverted_index.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>

TEST_CASE("JSONL loader reads documents correctly") {
    const auto path =
        std::filesystem::temp_directory_path() / "search_engine_test.jsonl";

    {
        std::ofstream file(path);
        file << R"({"id":"42","title":"Computer Science","url":"https://example.com","text":"Study of computation"})" << '\n';
        file << R"({"id":"43","title":"Music","url":"https://example.org","text":"Study of sound"})" << '\n';
    }

    const auto documents = load_documents_jsonl(path.string());

    REQUIRE(documents.size() == 2);
    CHECK(documents[0].id == 42);
    CHECK(documents[0].title == "Computer Science");
    CHECK(documents[0].content == "Study of computation");
    CHECK(documents[0].url == "https://example.com");

    std::filesystem::remove(path);
}

TEST_CASE("JSONL loader skips empty lines") {
    const auto path =
        std::filesystem::temp_directory_path() / "search_engine_empty_lines.jsonl";

    {
        std::ofstream file(path);
        file << '\n';
        file << R"({"id":"1","title":"Test","url":"https://example.com","text":"Content"})" << '\n';
        file << "   \n";
    }

    const auto documents = load_documents_jsonl(path.string());

    CHECK(documents.size() == 1);

    std::filesystem::remove(path);
}

TEST_CASE("JSONL loader reports malformed records") {
    const auto path =
        std::filesystem::temp_directory_path() / "search_engine_invalid.jsonl";

    {
        std::ofstream file(path);
        file << R"({"id":"not-a-number","title":"Test","url":"url","text":"Content"})";
    }

    REQUIRE_THROWS_AS(
        load_documents_jsonl(path.string()),
        std::runtime_error
    );

    std::filesystem::remove(path);
}

TEST_CASE("JSONL loader rejects missing required fields") {
    const auto path =
        std::filesystem::temp_directory_path() / "search_engine_missing.jsonl";

    {
        std::ofstream file(path);
        file << R"({"id":"1","title":"Test","text":"Content"})";
    }

    REQUIRE_THROWS_AS(
        load_documents_jsonl(path.string()),
        std::runtime_error
    );

    std::filesystem::remove(path);
}

TEST_CASE("Loaded documents can be added to the inverted index") {
    const auto path =
        std::filesystem::temp_directory_path() / "search_engine_index_test.jsonl";

    {
        std::ofstream file(path);
        file << R"({"id":"42","title":"Computer Science","url":"https://example.com","text":"Study of computation"})" << '\n';
        file << R"({"id":"43","title":"Music","url":"https://example.org","text":"Study of sound"})" << '\n';
    }

    const auto documents = load_documents_jsonl(path.string());

    InvertedIndex index;

    for (const auto &document : documents) {
        index.add_document(document);
    }

    const auto results = index.get_document_ids_for_term("computation");

    REQUIRE(results.size() == 1);
    CHECK(results[0] == 42);

    std::filesystem::remove(path);
}
