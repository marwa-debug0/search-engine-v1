def load_qrels(filepath):
    """Load TREC relevance judgments."""
    qrels = {}

    with open(filepath, "r", encoding="utf-8") as file:
        for line in file:
            fields = line.split()

            if not fields:
                continue

            if len(fields) != 4:
                raise ValueError(f"Invalid qrels line: {line.strip()}")

            query_id, _, doc_id, relevance = fields

            qrels.setdefault(query_id, {})[doc_id] = int(relevance)

    return qrels


def load_run(filepath):
    """Load a TREC run file and return ranked document IDs per query."""
    results = {}

    with open(filepath, "r", encoding="utf-8") as file:
        for line in file:
            fields = line.split()

            if not fields:
                continue

            if len(fields) != 6:
                raise ValueError(f"Invalid run line: {line.strip()}")

            query_id, _, doc_id, rank, score, _ = fields

            results.setdefault(query_id, []).append(
                (int(rank), doc_id)
            )

    return {
        query_id: [
            doc_id for _, doc_id in sorted(documents)
        ]
        for query_id, documents in results.items()
    }


# Exporting our BM25 results into a TREC run format

def save_run(results, filepath, run_tag="bm25"):
    """Save ranked search results in TREC run format."""
    with open(filepath, "w", encoding="utf-8") as file:
        for query_id, documents in results.items():
            for rank, (doc_id, score) in enumerate(documents, start=1):
                file.write(
                    f"{query_id} Q0 {doc_id} {rank} "
                    f"{score:.8f} {run_tag}\n"
                )
