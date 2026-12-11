#Convert string document IDs into integer IDs.
#Preserve the original IDs in a mapping file.
# Convert corpus records into our existing JSONL format.
# Convert BEIR qrels into TREC format.
# Leave the original benchmark files untouched.



import argparse
import json
from pathlib import Path


def prepare_dataset(dataset_name):
    source = Path("datasets") / dataset_name
    output = Path("datasets/processed") / dataset_name
    output.mkdir(parents=True, exist_ok=True)

    doc_id_map = {}

    # Convert BEIR documents to our engine's JSONL format.
    with open(source / "corpus.jsonl", encoding="utf-8") as infile, \
         open(output / "corpus.jsonl", "w", encoding="utf-8") as outfile:

        for line in infile:
            doc = json.loads(line)

            original_id = doc["_id"]
            new_id = len(doc_id_map) + 1
            doc_id_map[original_id] = new_id

            metadata = doc.get("metadata", {})

            converted = {
                "id": str(new_id),  # Match the C++ JSONL loader's expected format.
                "title": doc.get("title", ""),
                "url": metadata.get("url", ""),
                "text": doc.get("text", "")
            }

            outfile.write(json.dumps(converted) + "\n")

    # Save the original-to-integer ID mapping.
    with open(output / "doc_id_map.json", "w", encoding="utf-8") as f:
        json.dump(doc_id_map, f, indent=2)

    # Preserve query IDs and texts.
    with open(source / "queries.jsonl", encoding="utf-8") as infile, \
         open(output / "queries.jsonl", "w", encoding="utf-8") as outfile:

        for line in infile:
            query = json.loads(line)

            converted = {
                "id": query["_id"],
                "text": query["text"]
            }

            outfile.write(json.dumps(converted) + "\n")

    # Convert every available qrels split to TREC format.
    qrels_dir = source / "qrels"

    for qrels_file in qrels_dir.glob("*.tsv"):
        output_file = output / f"qrels_{qrels_file.stem}.txt"

        with open(qrels_file, encoding="utf-8") as infile, \
             open(output_file, "w", encoding="utf-8") as outfile:

            for line in infile:
                fields = line.strip().split()

                if not fields or fields[0] == "query-id":
                    continue

                query_id, corpus_id, relevance = fields

                if corpus_id not in doc_id_map:
                    raise ValueError(f"Unknown corpus ID: {corpus_id}")

                outfile.write(
                    f"{query_id} 0 {doc_id_map[corpus_id]} {relevance}\n"
                )

    print(f"Prepared {dataset_name} successfully.")
    print(f"Documents: {len(doc_id_map)}")
    print(f"Queries: {sum(1 for _ in open(output / 'queries.jsonl'))}")
    print(f"Qrels splits: {[f.stem for f in qrels_dir.glob('*.tsv')]}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--dataset",
        choices=["scifact", "nfcorpus"],
        required=True
    )

    args = parser.parse_args()
    prepare_dataset(args.dataset)
