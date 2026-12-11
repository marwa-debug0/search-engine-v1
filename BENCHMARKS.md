## Initial CPU Profiling

### Environment
- Platform: macOS 15.5
- Architecture: ARM64 (Apple Silicon)
- Build configuration: `RelWithDebInfo`
- Dataset: approximately 10,000 Wikipedia documents
- Profiler: macOS `sample`
- Sampling interval: 1 ms
- Sampling duration: 30 seconds

### Workload
The interactive CLI was tested with:
- `music theory`
- `computer AND science`
- `music OR programming`
- `computer AND NOT music`

Each query was executed once during the sampling session.

### Observations

The sampling report showed two notable areas of CPU activity inside `TfidfScorer::search()`:

1. **Document norm accumulation:** `unordered_map` operations used to accumulate document vector norms (`tfidf_scorer.cpp:65`).
2. **IDF calculation:** logarithm calculations during TF-IDF weighting (`tfidf_scorer.cpp:61`).

The profiler also showed that most samples were spent waiting for terminal input (`std::getline`). Therefore, this run is preliminary and does not provide reliable active-search CPU percentages.

### Potential Optimization

Document vector norms are recalculated across the entire collection on every search. Caching these norms after index construction could avoid repeated work, provided the index remains unchanged.


# BM25 Benchmark Results

## 1. Overview

This report evaluates the C++ search engine's BM25 implementation using two datasets from the BEIR benchmark:

- **SciFact**
- **NFCorpus**

The objective is to measure retrieval quality by comparing BM25-ranked documents against human relevance judgments.

## 2. Experimental Setup

### Datasets

| Dataset | Corpus documents | Total queries | Evaluation split |
|---|---:|---:|---|
| SciFact | 5,183 | 1,109 | Test |
| NFCorpus | 3,633 | 3,237 | Test |

Only the test relevance judgments (`qrels_test.txt`) are used for evaluation.

### Preprocessing

Documents and queries use the same text-processing pipeline:

1. Tokenization
2. English stopword removal
3. Porter2 stemming using Snowball

Document lengths are measured after preprocessing.

### BM25 Configuration

The following default parameters are used:

| Parameter | Value | Description |
|---|---:|---|
| k1 | 1.5 | Controls term-frequency saturation |
| b | 0.75 | Controls document-length normalization |

The implementation uses the positive BM25 IDF variant:

\[
IDF(t)=\ln\left(1+\frac{N-df(t)+0.5}{df(t)+0.5}\right)
\]

### Retrieval Configuration

- Ranking algorithm: BM25
- Maximum retrieved documents per query: 100
- Output format: TREC run format
- Run tag: `bm25`

## 3. Evaluation Metrics

The evaluation harness calculates four metrics:

- **Precision@10:** Proportion of the top 10 retrieved documents that are relevant.
- **Recall@100:** Proportion of all relevant documents retrieved within the top 100.
- **MRR:** Mean reciprocal rank of
