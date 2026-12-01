#pragma once

#include <string>
#include <vector>

#include "document.hpp"

std::vector<Document> load_documents_jsonl(
    const std::string &file_path
);
