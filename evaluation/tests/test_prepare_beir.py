
import json
import pytest

from prepare_beir import prepare_dataset


def create_sample_dataset(root):
    source = root / "datasets" / "scifact"
    qrels_dir = source / "qrels"
    qrels_dir.mkdir(parents=True)

    corpus = [
        {
            "_id": "MED-10",
            "title": "First document",
            "text": "Document about medicine.",
            "metadata": {"url": "https://example.com/1"}
        },
        {
            "_id": "PLAIN-3",
            "text": "Second document.",
            "metadata": {}
        }
    ]

    queries = [
        {"_id": "Q1", "text": "What is medicine?"}
    ]

    with open(source / "corpus.jsonl", "w") as f:
        for doc in corpus:
            f.write(json.dumps(doc) + "\n")

    with open(source / "queries.jsonl", "w") as f:
        for query in queries:
            f.write(json.dumps(query) + "\n")

    with open(qrels_dir / "test.tsv", "w") as f:
        f.write("query-id\tcorpus-id\tscore\n")
        f.write("Q1\tMED-10\t2\n")
        f.write("Q1\tPLAIN-3\t1\n")

    return source


def test_prepare_beir_dataset(tmp_path, monkeypatch):
    create_sample_dataset(tmp_path)
    monkeypatch.chdir(tmp_path)

    prepare_dataset("scifact")

    output = tmp_path / "datasets" / "processed" / "scifact"

    # Check document conversion and IDs.
    with open(output / "corpus.jsonl") as f:
        documents = [json.loads(line) for line in f]

    assert len(documents) == 2
    assert documents[0]["id"] == "1"
    assert documents[0]["title"] == "First document"
    assert documents[1]["id"] == "2"
    assert documents[1]["title"] == ""

    # Check original ID mapping.
    with open(output / "doc_id_map.json") as f:
        mapping = json.load(f)

    assert mapping == {"MED-10": 1, "PLAIN-3": 2}

    # Check query conversion.
    with open(output / "queries.jsonl") as f:
        queries = [json.loads(line) for line in f]

    assert queries == [
        {"id": "Q1", "text": "What is medicine?"}
    ]

    # Check TREC qrels conversion.
    with open(output / "qrels_test.txt") as f:
        qrels = f.read().splitlines()

    assert qrels == [
        "Q1 0 1 2",
        "Q1 0 2 1"
    ]


def test_unknown_qrels_document_raises_error(tmp_path, monkeypatch):
    source = create_sample_dataset(tmp_path)

    with open(source / "qrels" / "test.tsv", "a") as f:
        f.write("Q1\tUNKNOWN-DOC\t1\n")

    monkeypatch.chdir(tmp_path)

    with pytest.raises(ValueError, match="Unknown corpus ID"):
        prepare_dataset("scifact")
