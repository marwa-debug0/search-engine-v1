
cmake_minimum_required(VERSION 3.10)
project(search_engine_v0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    rapidcheck
    GIT_REPOSITORY https://github.com/emil-e/rapidcheck.git
    GIT_TAG master
)

FetchContent_MakeAvailable(rapidcheck)

find_package(Catch2 3 REQUIRED)
find_package(nlohmann_json 3.11 REQUIRED)

find_path(SNOWBALL_INCLUDE_DIR
    NAME libstemmer.h
    PATHS /opt/homebrew/opt/snowball/include
)

find_library(SNOWBALL_LIBRARY
    NAMES stemmer
    PATHS /opt/homebrew/opt/snowball/lib
)

if(NOT SNOWBALL_INCLUDE_DIR OR NOT SNOWBALL_LIBRARY)
    message(FATAL_ERROR "Snowball library not found")
endif()

# Shared search engine implementation.
set(SEARCH_ENGINE_SOURCES
    engine/src/tokenizer.cpp
    engine/src/stemmer.cpp
    engine/src/text_processor.cpp
    engine/src/stopword_filter.cpp
    engine/src/inverted_index.cpp
    engine/src/posting_list_ops.cpp
    engine/src/query_tokenizer.cpp
    engine/src/query_parser.cpp
    engine/src/boolean_query_executor.cpp
    engine/src/query_engine.cpp
    engine/src/tfidf_scorer.cpp
    engine/src/jsonl_loader.cpp
    engine/src/bm25_scorer.cpp
)

# Interactive search engine.
add_executable(search_engine_v0
    engine/src/main.cpp
    ${SEARCH_ENGINE_SOURCES}
)

# BM25 benchmark executable.
add_executable(bm25_benchmark
    engine/src/bm25_benchmark.cpp
    ${SEARCH_ENGINE_SOURCES}
)

# Unit and property tests.
add_executable(search_engine_tests
    tests/test_main.cpp
    tests/test_properties.cpp
    tests/test_jsonl_loader.cpp
    ${SEARCH_ENGINE_SOURCES}
)

foreach(target search_engine_v0 bm25_benchmark search_engine_tests)
    target_include_directories(${target} PRIVATE
        engine/include
        ${SNOWBALL_INCLUDE_DIR}
    )

    target_link_libraries(${target} PRIVATE
        ${SNOWBALL_LIBRARY}
        nlohmann_json::nlohmann_json
    )
endforeach()

target_link_libraries(search_engine_tests PRIVATE
    Catch2::Catch2WithMain
    rapidcheck
)

include(CTest)
include(Catch)

catch_discover_tests(
    search_engine_tests
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
