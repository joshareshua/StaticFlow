#!/usr/bin/env python3
import csv
import json
import math
import statistics
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RAW = ROOT / "results" / "raw" / "stage10.jsonl"
PROCESSED = ROOT / "results" / "processed"


def mean_ci(values):
    if not values:
        return 0.0, 0.0, 0.0
    mu = statistics.mean(values)
    if len(values) == 1:
        return mu, mu, mu
    sd = statistics.stdev(values)
    half = 1.96 * sd / math.sqrt(len(values))
    return mu, mu - half, mu + half


def main():
    rows = [json.loads(line) for line in RAW.read_text().splitlines() if line.strip()]
    groups = defaultdict(list)
    for row in rows:
        key = (
            row.get("suite", ""),
            row["impl"],
            row["workload"],
            row["mode"],
            row["payload"],
            row["capacity"],
            row["batch"],
        )
        groups[key].append(row)

    PROCESSED.mkdir(parents=True, exist_ok=True)
    out_csv = PROCESSED / "summary.csv"
    fields = [
        "suite", "impl", "workload", "mode", "payload", "capacity", "batch",
        "trials", "throughput_mean", "throughput_ci_low", "throughput_ci_high",
        "throughput_cv", "p50_mean", "p99_mean", "p999_mean", "max_mean",
        "retries_mean", "cpu_mean", "footprint_bytes", "ok_all",
    ]
    summaries = []
    with out_csv.open("w", newline="") as fh:
        writer = csv.DictWriter(fh, fieldnames=fields)
        writer.writeheader()
        for key, items in sorted(groups.items()):
            thr = [x["throughput_msgs_s"] for x in items]
            mu, lo, hi = mean_ci(thr)
            cv = (statistics.stdev(thr) / mu) if len(thr) > 1 and mu else 0.0
            rec = {
                "suite": key[0],
                "impl": key[1],
                "workload": key[2],
                "mode": key[3],
                "payload": key[4],
                "capacity": key[5],
                "batch": key[6],
                "trials": len(items),
                "throughput_mean": mu,
                "throughput_ci_low": lo,
                "throughput_ci_high": hi,
                "throughput_cv": cv,
                "p50_mean": statistics.mean(x["latency_p50_ns"] for x in items),
                "p99_mean": statistics.mean(x["latency_p99_ns"] for x in items),
                "p999_mean": statistics.mean(x["latency_p999_ns"] for x in items),
                "max_mean": statistics.mean(x["latency_max_ns"] for x in items),
                "retries_mean": statistics.mean(x["retries"] for x in items),
                "cpu_mean": statistics.mean(x["cpu_utilization"] for x in items),
                "footprint_bytes": items[0]["footprint_bytes"],
                "ok_all": all(x["ok"] for x in items),
            }
            writer.writerow(rec)
            summaries.append(rec)
    (PROCESSED / "summary.json").write_text(json.dumps(summaries, indent=2) + "\n")
    print(out_csv)


if __name__ == "__main__":
    main()
