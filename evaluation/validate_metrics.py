# Testing our sample using ranx, abd comparing it against our implementation


import math
import argparse

from ranx import Qrels, Run, evaluate as ranx_evaluate

from evaluation_io import load_qrels, load_run
from evaluate import evaluate as our_evaluate


def main():
    parser = argparse.ArgumentParser(description="Validate metrics against ranx.")
    parser.add_argument("--qrels", required=True)
    parser.add_argument("--run", required=True)
    args = parser.parse_args()

    # Load the same files using both implementations.
    our_qrels = load_qrels(args.qrels)
    our_results = load_run(args.run)

    ranx_qrels = Qrels.from_file(args.qrels, kind="trec")
    ranx_run = Run.from_file(args.run, kind="trec")

    # Calculate metrics independently.
    our_scores = our_evaluate(our_qrels, our_results)

    ranx_scores = ranx_evaluate(
        ranx_qrels,
        ranx_run,
        ["precision@10", "recall@100", "mrr", "ndcg_burges@10"],
        make_comparable=True,
    )

    print("\nMetric validation")
    print("-----------------")

    all_match = True

    for metric, our_score in our_scores.items():
        ranx_metric = "ndcg_burges@10" if metric == "ndcg@10" else metric
        ranx_score = ranx_scores[ranx_metric]
        matches = math.isclose(
            our_score, ranx_score, rel_tol=1e-5, abs_tol=1e-4
        )

        print(
            f"{metric:<15} "
            f"Our implementation: {our_score:.4f} | "
            f"ranx: {ranx_score:.4f} | "
            f"{'PASS' if matches else 'FAIL'}"
        )

        if not matches:
            all_match = False

    if not all_match:
        raise SystemExit("\nValidation failed: metric results differ.")

    print("\nAll metrics match ranx!")


if __name__ == "__main__":
    main()
