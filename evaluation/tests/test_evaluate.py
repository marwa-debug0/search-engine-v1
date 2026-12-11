
import pytest
from evaluate import evaluate


def test_evaluate():
    qrels = {
        "Q1": {
            "D1": 2,
            "D2": 1,
            "D3": 0,
        }
    }

    results = {
        "Q1": ["D3", "D1", "D2"]
    }

    scores = evaluate(qrels, results)

    assert scores["precision@10"] == pytest.approx(0.2)
    assert scores["recall@100"] == pytest.approx(1.0)
    assert scores["mrr"] == pytest.approx(0.5)
    assert 0.0 < scores["ndcg@10"] < 1.0


def test_missing_query_results():
    qrels = {
        "Q1": {"D1": 2}
    }

    scores = evaluate(qrels, {})

    assert scores["precision@10"] == 0.0
    assert scores["recall@100"] == 0.0
    assert scores["mrr"] == 0.0
    assert scores["ndcg@10"] == 0.0
