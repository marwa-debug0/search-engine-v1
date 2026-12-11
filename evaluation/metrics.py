def precision_at_k(retrieved, relevant, k):
    """Fraction of the top-k retrieved documents that are relevant."""
    if k <= 0:
        raise ValueError("k must be positive")

    top_k = retrieved[:k]
    relevant_set = set(relevant)

    return sum(doc_id in relevant_set for doc_id in top_k) / k


def recall_at_k(retrieved, relevant, k):
    """Fraction of all relevant documents found in the top-k results."""
    if k <= 0:
        raise ValueError("k must be positive")

    relevant_set = set(relevant)

    if not relevant_set:
        return 0.0

    top_k = retrieved[:k]
    found = sum(doc_id in relevant_set for doc_id in top_k)

    return found / len(relevant_set)



def reciprocal_rank(retrieved, relevant):
    """Return the reciprocal rank of the first relevant result."""
    relevant_set = set(relevant)

    for rank, doc_id in enumerate(retrieved, start=1):
        if doc_id in relevant_set:
            return 1.0 / rank

    return 0.0


# MRR

def mean_reciprocal_rank(results, qrels):
    """Average reciprocal rank across queries."""
    if not results:
        return 0.0

    scores = [
        reciprocal_rank(
            results.get(query_id, []),
            {
                doc_id
                for doc_id, relevance in qrels.get(query_id, {}).items()
                if relevance > 0
            }
        )
        for query_id in results
    ]

    return sum(scores) / len(scores)


# nDGC

import math


def dcg_at_k(retrieved, relevance, k):
    """Calculate discounted cumulative gain at k."""
    if k <= 0:
        raise ValueError("k must be positive")

    score = 0.0

    for rank, doc_id in enumerate(retrieved[:k], start=1):
        rel = relevance.get(doc_id, 0)
        score += (2 ** rel - 1) / math.log2(rank + 1)

    return score


def ndcg_at_k(retrieved, relevance, k):
    """Calculate normalized discounted cumulative gain at k."""
    actual_dcg = dcg_at_k(retrieved, relevance, k)

    ideal_relevance = sorted(relevance.values(), reverse=True)
    ideal_dcg = 0.0

    for rank, rel in enumerate(ideal_relevance[:k], start=1):
        ideal_dcg += (2 ** rel - 1) / math.log2(rank + 1)

    if ideal_dcg == 0:
        return 0.0

    return actual_dcg / ideal_dcg
