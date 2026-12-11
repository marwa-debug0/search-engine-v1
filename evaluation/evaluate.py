# Load the benchmark qrels.
#Load our BM25 run file.
#Match retrieved document IDs against relevance judgments.
#Calculate all four metrics.
#Display the final results.


import argparse

from evaluation_io import load_qrels, load_run
from metrics import (
    precision_at_k,
    recall_at_k,
    reciprocal_rank,
    ndcg_at_k,
)


def evaluate(qrels, results):
    """Evaluate a retrieval run against relevance judgments."""
    scores = {
        "precision@10": [],
        "recall@100": [],
        "mrr": [],
        "ndcg@10": [],
    }

    # Evaluate every query in the ground-truth dataset.
    for query_id, relevance in qrels.items():
        retrieved = results.get(query_id, [])

        relevant_docs = {
            doc_id
            for doc_id, score in relevance.items()
            if score > 0
        }

        scores["precision@10"].append(
            precision_at_k(retrieved, relevant_docs, 10)
        )

        scores["recall@100"].append(
            recall_at_k(retrieved, relevant_docs, 100)
        )

        scores["mrr"].append(
            reciprocal_rank(retrieved, relevant_docs)
        )

        scores["ndcg@10"].append(
            ndcg_at_k(retrieved, relevance, 10)
        )

    # Calculate the mean across all benchmark queries.
    return {
        metric: sum(values) / len(values) if values else 0.0
        for metric, values in scores.items()
    }


def main():
    parser = argparse.ArgumentParser(
        description="Evaluate a search engine run against TREC qrels."
    )

    parser.add_argument("--qrels", required=True)
    parser.add_argument("--run", required=True)

    args = parser.parse_args()

    qrels = load_qrels(args.qrels)
    results = load_run(args.run)

    scores = evaluate(qrels, results)

    print("\nEvaluation Results")
    print("------------------")

    for metric, score in scores.items():
        print(f"{metric:<15}: {score:.4f}")


if __name__ == "__main__":
    main()
