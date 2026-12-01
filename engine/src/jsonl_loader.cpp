#include "../include/search_engine/jsonl_loader.hpp"

#include <charconv>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>

#include <nlohmann/json.hpp>

std::vector<Document> load_documents_jsonl(
    const std::string &file_path
) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open JSONL file: " + file_path
        );
    }

    std::vector<Document> documents;
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(file, line)) {
        ++line_number;

        // Ignore empty lines.
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        try {
            const auto json = nlohmann::json::parse(line);

            const std::string id_string = json.at("id").get<std::string>();
            const std::string title = json.at("title").get<std::string>();
            const std::string url = json.at("url").get<std::string>();
            const std::string content = json.at("text").get<std::string>();

            int id = 0;

            const auto [ptr, error] = std::from_chars(
                id_string.data(),
                id_string.data() + id_string.size(),
                id
            );

            if (error != std::errc{} ||
                ptr != id_string.data() + id_string.size()) {
                throw std::runtime_error("Invalid document ID: " + id_string);
            }

            documents.push_back({id, title, content, url});
        }
        catch (const std::exception &error) {
            throw std::runtime_error(
                "Error at line " + std::to_string(line_number) +
                ": " + error.what()
            );
        }
    }

    if (file.bad()) {
        throw std::runtime_error("Error while reading JSONL file: " + file_path);
    }

    return documents;
}
