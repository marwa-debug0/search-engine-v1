cmake_minimum_required(VERSION 3.10)
project(search_engine_v0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(search_engine_v0 engine/src/main.cpp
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


find_package(Catch2 3 REQUIRED)
add_executable(search_engine_tests
    tests/test_main.cpp
    tests/test_properties.cpp
    tests/test_jsonl_loader.cpp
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

find_path(SNOWBALL_INCLUDE_DIR
    NAME libstemmer.h
    PATHS /opt/homebrew/opt/snowball/lib
)

find_library(SNOWBALL_LIBRARY
    NAMES stemmer
    PATHS /opt/homebrew/opt/snowball/lib
)

if(NOT SNOWBALL_INCLUDE_DIR OR NOT SNOWBALL_LIBRARY)
    message(FATAL_ERROR "Snowball library not found")
endif()

target_include_directories(search_engine_v0 PRIVATE engine/include)

target_link_libraries(search_engine_tests PRIVATE Catch2::Catch2WithMain)
target_include_directories(search_engine_tests PRIVATE engine/include)

target_include_directories(search_engine_v0 PRIVATE ${SNOWBALL_INCLUDE_DIR})
target_link_libraries(search_engine_v0 PRIVATE ${SNOWBALL_LIBRARY})

target_include_directories(search_engine_tests PRIVATE engine/include)
target_link_libraries(search_engine_tests PRIVATE ${SNOWBALL_LIBRARY})

target_link_libraries(search_engine_tests PRIVATE rapidcheck)

include(CTest)
include(Catch)
catch_discover_tests(
    search_engine_tests
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

# Added RapidCheck for testing
include(FetchContent)

FetchContent_Declare(
    rapidcheck
    GIT_REPOSITORY https://github.com/emil-e/rapidcheck.git
    GIT_TAG master
)

FetchContent_MakeAvailable(rapidcheck)


# Find nlohmann_json
find_package(nlohmann_json 3.11 REQUIRED)
target_link_libraries(search_engine_v0 PRIVATE
    ${SNOWBALL_LIBRARY}
    nlohmann_json::nlohmann_json
)

target_link_libraries(search_engine_tests PRIVATE
    ${SNOWBALL_LIBRARY}
    nlohmann_json::nlohmann_json
)
