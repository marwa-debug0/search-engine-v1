
from evaluation_io import load_qrels, load_run


def test_load_qrels(tmp_path):
    file = tmp_path / "qrels.txt"
    file.write_text(
        "Q1 0 D1 2\n"
        "Q1 0 D2 0\n"
        "Q2 0 D3 1\n"
    )

    result = load_qrels(file)

    assert result == {
        "Q1": {"D1": 2, "D2": 0},
        "Q2": {"D3": 1},
    }


def test_load_run(tmp_path):
    file = tmp_path / "run.txt"
    file.write_text(
        "Q1 Q0 D2 2 0.82 search_engine\n"
        "Q1 Q0 D1 1 0.95 search_engine\n"
    )

    result = load_run(file)

    assert result == {
        "Q1": ["D1", "D2"]
    }


from evaluation_io import save_run


def test_save_run(tmp_path):
    file = tmp_path / "run.txt"

    results = {
        "Q1": [
            ("12", 8.42),
            ("8", 6.31)
        ]
    }

    save_run(results, file)

    assert file.read_text(encoding="utf-8") == (
        "Q1 Q0 12 1 8.42000000 bm25\n"
        "Q1 Q0 8 2 6.31000000 bm25\n"
    )
