
import pytest
import math

from metrics import precision_at_k, recall_at_k


def test_precision_at_k():
    retrieved = ["D1", "D2", "D3", "D4"]
    relevant = {"D1", "D3"}

    assert precision_at_k(retrieved, relevant, 4) == 0.5
    assert precision_at_k(retrieved, relevant, 2) == 0.5


def test_recall_at_k():
    retrieved = ["D1", "D2", "D3", "D4"]
    relevant = {"D1", "D3", "D5"}

    assert recall_at_k(retrieved, relevant, 2) == pytest.approx(1 / 3)
    assert recall_at_k(retrieved, relevant, 4) == pytest.approx(2 / 3)


def test_empty_relevant_set():
    assert recall_at_k(["D1", "D2"], set(), 2) == 0.0


def test_invalid_k():
    with pytest.raises(ValueError):
        precision_at_k(["D1"], {"D1"}, 0)

    with pytest.raises(ValueError):
        recall_at_k(["D1"], {"D1"}, -1)


def test_fewer_results_than_k():
    assert precision_at_k(["D1"], {"D1"}, 5) == 0.2



from metrics import reciprocal_rank, mean_reciprocal_rank


def test_reciprocal_rank():
    assert reciprocal_rank(["D1", "D2", "D3"], {"D2"}) == 0.5
    assert reciprocal_rank(["D1", "D2"], {"D3"}) == 0.0
    assert reciprocal_rank(["D1", "D2"], {"D1"}) == 1.0


def test_mean_reciprocal_rank():
    results = {
        "Q1": ["D1", "D2"],
        "Q2": ["D3", "D4"],
    }

    qrels = {
        "Q1": {"D2": 1},
        "Q2": {"D3": 1},
    }

    assert mean_reciprocal_rank(results, qrels) == 0.75


def test_mrr_ignores_non_relevant_documents():
    results = {"Q1": ["D1", "D2"]}
    qrels = {"Q1": {"D2": 0}}

    assert mean_reciprocal_rank(results, qrels) == 0.0



from metrics import dcg_at_k, ndcg_at_k


def test_dcg_at_k():
    relevance = {"D1": 3, "D2": 2, "D3": 1}

    expected = (
        7 / 1 +
        3 / math.log2(3) +
        1 / math.log2(4)
    )

    assert dcg_at_k(["D1", "D2", "D3"], relevance, 3) == pytest.approx(expected)


def test_ndcg_ideal_ranking():
    relevance = {"D1": 3, "D2": 2, "D3": 1}

    assert ndcg_at_k(["D1", "D2", "D3"], relevance, 3) == pytest.approx(1.0)


def test_ndcg_reversed_ranking():
    relevance = {"D1": 3, "D2": 2, "D3": 1}

    score = ndcg_at_k(["D3", "D2", "D1"], relevance, 3)

    assert 0.0 < score < 1.0


def test_ndcg_no_relevant_documents():
    relevance = {"D1": 0, "D2": 0}

    assert ndcg_at_k(["D1", "D2"], relevance, 2) == 0.0


def test_ndcg_invalid_k():
    with pytest.raises(ValueError):
        ndcg_at_k(["D1"], {"D1": 1}, 0)
