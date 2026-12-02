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
