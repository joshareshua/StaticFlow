#!/usr/bin/env python3
"""Run the staged Stage 10 benchmark matrix and write raw JSONL results."""

from __future__ import annotations

import argparse
import json
import os
import random
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BENCH = ROOT / "build-bench" / "spsc_bench"
RAW = ROOT / "results" / "raw" / "stage10.jsonl"

EXTERNAL = [
    "staticflow_default",
    "staticflow_manual",
    "rigtorp",
    "boost",
    "moodycamel",
    "folly",
    "atomic_queue",
    "drogalis",
]
ABLATION = [
    "mutex",
    "seq_cst",
    "acq_rel",
    "padded",
    "cached",
    "stage6",
    "stage7",
    "stage8",
    "staticflow_default",
    "staticflow_manual",
]
WORKLOADS = [
    "saturated",
    "bursty",
    "latency",
    "producer_faster",
    "consumer_faster",
    "mixed",
]


def job(**kwargs):
    base = {
        "payload": 64,
        "capacity": 1024,
        "batch": 1,
        "mode": "copy",
        "workload": "saturated",
        "warmup": 0.04,
        "measure": 0.16,
    }
    base.update(kwargs)
    return base


def build_jobs(eval_tuned: bool):
    jobs = []
    for impl in EXTERNAL:
        jobs.append(job(impl=impl, suite="external_throughput"))
        jobs.append(job(impl=impl, suite="external_latency", workload="latency"))
    for impl in ABLATION:
        jobs.append(job(impl=impl, suite="ablation"))
    for payload in (8, 64, 256, 1024):
        for impl in ("staticflow_default", "staticflow_manual", "rigtorp", "drogalis"):
            jobs.append(job(impl=impl, payload=payload, suite="payload"))
    for capacity in (64, 1024, 65536):
        for impl in ("staticflow_default", "staticflow_manual", "rigtorp", "folly"):
            jobs.append(job(impl=impl, capacity=capacity, suite="capacity"))
    for batch in (1, 2, 4, 8, 16, 32, 64):
        jobs.append(job(impl="staticflow_manual", batch=batch, mode="batch", suite="batch"))
        jobs.append(job(impl="staticflow_default", batch=batch, mode="batch", suite="batch"))
        jobs.append(job(impl="rigtorp", batch=batch, mode="copy", suite="batch_repeated_single"))
    for workload in WORKLOADS:
        for impl in ("staticflow_manual", "rigtorp", "drogalis", "mutex"):
            jobs.append(job(impl=impl, workload=workload, suite="workload"))
    for impl in ("staticflow_manual", "rigtorp", "folly"):
        jobs.append(job(impl=impl, mode="inplace", suite="inplace"))
    if eval_tuned:
        tuned_impls = (
            "staticflow_default",
            "staticflow_manual",
            "staticflow_tuned",
            "rigtorp",
            "drogalis",
        )
        for impl in tuned_impls:
            jobs.append(job(impl=impl, suite="tuned_eval_copy", mode="copy", batch=1))
            jobs.append(job(impl=impl, suite="tuned_eval_batch64", mode="batch", batch=64))
            jobs.append(job(impl=impl, suite="tuned_unseen_payload", payload=256, mode="copy"))
            jobs.append(job(impl=impl, suite="tuned_unseen_workload", workload="bursty", mode="copy"))
    return jobs


def run_one(job, trial, seed, out_path):
    cmd = [
        str(BENCH),
        "--impl", job["impl"],
        "--workload", job["workload"],
        "--mode", job["mode"],
        "--payload", str(job["payload"]),
        "--capacity", str(job["capacity"]),
        "--batch", str(job["batch"]),
        "--trial", str(trial),
        "--warmup", str(job["warmup"]),
        "--measure", str(job["measure"]),
        "--seed", str(seed),
        "--out", str(out_path),
    ]
    subprocess.check_call(cmd)
    record = json.loads(out_path.read_text())
    record["suite"] = job["suite"]
    return record


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--trials", type=int, default=5)
    parser.add_argument("--seed", type=int, default=20261227)
    parser.add_argument("--eval-tuned", action="store_true")
    parser.add_argument("--append", action="store_true")
    args = parser.parse_args()

    if not BENCH.exists():
        sys.exit(f"missing benchmark binary: {BENCH}")

    jobs = build_jobs(args.eval_tuned)
    rng = random.Random(args.seed)
    schedule = [(job, trial) for job in jobs for trial in range(args.trials)]
    rng.shuffle(schedule)

    RAW.parent.mkdir(parents=True, exist_ok=True)
    mode = "a" if args.append else "w"
    tmp = ROOT / "results" / "raw" / "_one.json"
    n = 0
    with RAW.open(mode) as out:
        for job, trial in schedule:
            record = run_one(job, trial, args.seed, tmp)
            out.write(json.dumps(record) + "\n")
            out.flush()
            n += 1
            print(f"[{n}/{len(schedule)}] {job['suite']} {job['impl']} "
                  f"trial={trial} thr={record['throughput_msgs_s']:.0f} ok={record['ok']}")
    print(f"wrote {n} records to {RAW}")


if __name__ == "__main__":
    main()
