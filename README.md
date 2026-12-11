# Search Engine V0

## Overview

A search engine built from scratch in C++.

The goal is to understand and implement the fundamental components of an information retrieval system, including:

- Text processing and tokenization
- Inverted indexing
- Boolean query processing
- Ranked retrieval using TF-IDF
- Efficient document retrieval

## Technologies

- C++17
- CMake
- Catch2 (testing)
- Snowball libstemmer (English Porter2 stemming)
- Snowball English stopword list
- RapidCheck (property-based testing)

## Architecture

### Text Processing

The text preprocessing pipeline is implemented through a reusable `TextProcessor` class.

Processing order:

1. Tokenization
2. Optional stopword filtering
3. Stemming

Stopword filtering can be enabled or disabled through `PreprocessingConfig`, and the stopword dataset can be selected using a file path.

The same preprocessing pipeline is used for document indexing and query-term lookup to ensure consistent term representation.

### Inverted Index

The inverted index maps each processed term to a posting list containing the document IDs and term frequencies of documents in which the term appears.

Each document ID can only be indexed once. Duplicate document IDs are rejected.

The index also provides access to all indexed document IDs, which is necessary for evaluating `NOT` queries.

### Posting List Operations

The engine supports three Boolean operations on sorted document ID vectors:

- Intersection: retrieves document IDs present in both lists.
- Union: combines document IDs from both lists without duplicates.
- Difference: retrieves document IDs present in the first list but not the second.

These operations use two-pointer algorithms with O(n + m) time complexity.

### Boolean Query Processing

The engine supports Boolean queries using:

- `AND`
- `OR`
- `NOT`
- Parentheses for explicit grouping

Operators are case-insensitive reserved keywords.

Operator precedence:

1. `NOT`
2. `AND`
3. `OR`

A recursive-descent parser converts queries into an Abstract Syntax Tree (AST). A separate Boolean query executor evaluates the AST against the inverted index.

`NOT` retrieves the complement of a result set relative to all indexed document IDs.

The complete query pipeline is:

1. Query tokenization
2. AST construction through parsing
3. Recursive Boolean expression evaluation
4. Return of matching document IDs

The query engine exposes `execute_boolean_query

### Ranked Retrieval (TF-IDF)

The engine supports ranked document retrieval using TF-IDF weighting and cosine similarity.

- Term frequency uses logarithmic weighting: `1 + ln(tf)`.
- Inverse document frequency uses smoothed weighting: `ln((N + 1) / (df + 1)) + 1`.
- Document vectors are normalized using their full term vectors.
- Query vectors are weighted and normalized using the same TF-IDF scheme.
- A min-heap maintains the top-k results efficiently.
- Results are sorted by descending score, with document ID as the ascending tie-breaker.

The `TfidfScorer` accepts preprocessed query terms. Query preprocessing is handled by the query layer.

### Property-Based Testing

The project uses RapidCheck alongside Catch2 to verify general algorithmic properties using randomly generated inputs.

Property tests cover:

- Posting list operations: commutativity, identity and difference invariants.
- Boolean queries: commutativity, idempotence and double negation.
- TF-IDF retrieval: score validity, result ordering, top-k limits and deterministic results.

Existing example-based tests are retained to verify specific expected behaviors and prevent regressions.


### JSONL loading

- JSONL document loading using nlohmann/json
- Interactive command-line search interface
- Combined Boolean filtering and TF-IDF ranking
- Search results displaying document titles, URLs, and relevance scores

### BM25 Ranking

The search engine supports BM25 (Best Matching 25) ranking alongside TF-IDF.

Implemented features:
- Configurable BM25 parameters (`k1` and `b`).
- Positive inverse document frequency (IDF).
- Document-length statistics maintained by the inverted index.
- Average document-length normalization.
- Candidate-document filtering, allowing BM25 to rank Boolean query results.
- Top-k result retrieval.
- Deterministic ranking: descending score, with ascending document ID for ties.

Default parameters:
- `k1 = 1.5`
- `b = 0.75`

BM25 receives preprocessed query terms, following the same preprocessing pipeline used by the inverted index.

Unit tests cover formula correctness, length normalization, parameter validation, candidate filtering, top-k behavior, empty queries, and deterministic tie-breaking.


## Evaluation Harness

The Python evaluation harness measures the quality of the search engine's rankings using standard Information Retrieval metrics:

- **Precision@10:** Proportion of the top 10 retrieved documents that are relevant.
- **Recall@100:** Proportion of all relevant documents retrieved within the top 100.
- **MRR:** Measures how highly the first relevant document is ranked.
- **nDCG@10:** Measures ranking quality while accounting for graded relevance.

### TREC Evaluation Format

The harness uses two files:

- **Qrels:** Independent relevance judgments supplied by the benchmark dataset. Each entry associates a query and document with a relevance score.
- **Run file:** The search engine's ranked results, containing query ID, document ID, rank, BM25 score, and run tag.

BM25 scores determine the retrieval order. The qrels provide the independent relevance labels used to evaluate that order.

The evaluator matches document IDs in the run file against the qrels:
- Precision, recall, and MRR use binary relevance (relevance > 0).
- nDCG uses the graded relevance scores.
- BM25 scores are not relevance labels; they influence evaluation only through the ranking they produce.

**Important:** Qrels must never be generated from BM25 results. Doing so would make evaluation circular. They must come independently from the benchmark's relevance judgments.

### Running the Evaluation

From the project root:

```bash
source evaluation/.venv/bin/activate

PYTHONPATH=evaluation pytest evaluation/tests/ -v

python evaluation/evaluate.py \
    --qrels evaluation/sample_data/qrels.txt \
    --run evaluation/sample_data/run.txt
```


### Metric Validation

Our custom evaluation metrics were validated against the `ranx` Information Retrieval library.

We compared:
- Precision@10
- Recall@100
- MRR
- nDCG@10 (using the exponential-gain/Burges variant)

All four metrics produced matching results on the sample TREC dataset.

This provides an independent check of our metric implementations.



## BEIR Benchmark Datasets

We use two BEIR datasets to evaluate our BM25 implementation:

| Dataset | Documents | Domain |
|---|---:|---|
| SciFact | 5,183 | Scientific fact checking |
| NFCorpus | 3,633 | Nutrition and biomedical information |

### Dataset Preparation

The original BEIR files are preserved under `datasets/`.

A Python preparation script (`evaluation/prepare_beir.py`) converts them into formats compatible with our search engine and evaluation pipeline.

The script:
- Converts BEIR string document IDs into integer IDs.
- Saves the original-to-integer ID mapping.
- Converts corpus documents into our engine's JSONL format.
- Preserves query IDs and query text.
- Converts BEIR qrels into standard four-column TREC format.
- Supports all available relevance splits.

Original benchmark files are not modified. Prepared datasets are stored under `datasets/processed/`.

### Preparing a Dataset

```bash
python evaluation/prepare_beir.py --dataset scifact
python evaluation/prepare_beir.py --dataset nfcorpus
```

Automated tests verify document conversion, ID mapping, query conversion, qrels conversion, and invalid document references.



### Running the BM25 Benchmark

A dedicated C++ executable, `bm25_benchmark`, evaluates BM25 on the prepared BEIR datasets.

Build the project:

```bash
cmake --build build -j4
```

Generate the SciFact run:

```bash
./build/bm25_benchmark \
    datasets/processed/scifact/corpus.jsonl \
    datasets/processed/scifact/queries.jsonl

mv bm25_run.txt bm25_run_scifact.txt
```

Generate the NFCorpus run:

```bash
./build/bm25_benchmark \
    datasets/processed/nfcorpus/corpus.jsonl \
    datasets/processed/nfcorpus/queries.jsonl

mv bm25_run.txt bm25_run_nfcorpus.txt
```

Evaluate the results against the test relevance judgments:

```bash
python evaluation/evaluate.py \
    --qrels datasets/processed/scifact/qrels_test.txt \
    --run bm25_run_scifact.txt

python evaluation/evaluate.py \
    --qrels datasets/processed/nfcorpus/qrels_test.txt \
    --run bm25_run_nfcorpus.txt
```

### Benchmark Results

The BM25 implementation was evaluated using the test splits of SciFact and NFCorpus.

| Metric | SciFact | NFCorpus |
|---|---:|---:|
| Precision@10 | 0.0910 | 0.2331 |
| Recall@100 | 0.9182 | 0.2446 |
| MRR | 0.6461 | 0.5370 |
| nDCG@10 | 0.6823 | 0.3247 |

For the experimental setup, metric definitions, and detailed discussion, see [BENCHMARKS.md](BENCHMARKS.md).
