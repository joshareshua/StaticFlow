#!/usr/bin/env python3
import csv
from pathlib import Path

import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parents[1]
SUMMARY = ROOT / "results" / "processed" / "summary.csv"
FIG = ROOT / "results" / "figures"


def load():
    with SUMMARY.open() as fh:
        return list(csv.DictReader(fh))


def f(row, key):
    return float(row[key])


def bar(rows, title, ylabel, path, value_key="throughput_mean"):
    labels = [r["impl"] for r in rows]
    values = [f(r, value_key) / (1e6 if value_key == "throughput_mean" else 1.0) for r in rows]
    fig, ax = plt.subplots(figsize=(10, 4.8))
    ax.bar(labels, values, color="#2b6cb0")
    ax.set_title(title)
    ax.set_ylabel(ylabel)
    ax.tick_params(axis="x", rotation=30)
    fig.tight_layout()
    fig.savefig(path, dpi=160)
    plt.close(fig)


def line(series, title, xlabel, ylabel, path):
    fig, ax = plt.subplots(figsize=(8.5, 4.8))
    for name, xs, ys in series:
        ax.plot(xs, ys, marker="o", label=name)
    ax.set_title(title)
    ax.set_xlabel(xlabel)
    ax.set_ylabel(ylabel)
    ax.legend()
    fig.tight_layout()
    fig.savefig(path, dpi=160)
    plt.close(fig)


def main():
    FIG.mkdir(parents=True, exist_ok=True)
    rows = load()

    ext = [r for r in rows if r["suite"] == "external_throughput"]
    ext.sort(key=lambda r: -f(r, "throughput_mean"))
    bar(ext, "External saturated throughput, 64 B, usable capacity 1024",
        "Throughput (million messages/s)", FIG / "external_throughput.png")

    lat = [r for r in rows if r["suite"] == "external_latency"]
    lat.sort(key=lambda r: f(r, "p99_mean"))
    bar(lat, "External low-rate p99 end-to-end latency",
        "p99 latency (ns)", FIG / "external_tail_latency.png", "p99_mean")

    abl = [r for r in rows if r["suite"] == "ablation"]
    order = ["mutex", "seq_cst", "acq_rel", "padded", "cached", "stage6", "stage7", "stage8",
             "staticflow_default", "staticflow_manual"]
    abl.sort(key=lambda r: order.index(r["impl"]) if r["impl"] in order else 99)
    bar(abl, "Internal ablation, saturated copy transfer",
        "Throughput (million messages/s)", FIG / "internal_ablation.png")

    batch_rows = [r for r in rows if r["suite"] == "batch" and r["impl"] == "staticflow_manual"]
    batch_rows.sort(key=lambda r: int(r["batch"]))
    line(
        [("throughput", [int(r["batch"]) for r in batch_rows],
          [f(r, "throughput_mean") / 1e6 for r in batch_rows])],
        "StaticFlow manual batch-size throughput",
        "Batch size", "Throughput (million messages/s)",
        FIG / "batch_throughput.png",
    )
    line(
        [("p99", [int(r["batch"]) for r in batch_rows],
          [f(r, "p99_mean") for r in batch_rows])],
        "StaticFlow manual batch-size p99 latency",
        "Batch size", "p99 latency (ns)",
        FIG / "batch_latency.png",
    )

    payload_series = []
    for impl in ("staticflow_manual", "rigtorp", "drogalis"):
        pts = [r for r in rows if r["suite"] == "payload" and r["impl"] == impl]
        pts.sort(key=lambda r: int(r["payload"]))
        payload_series.append((impl, [int(r["payload"]) for r in pts],
                               [f(r, "throughput_mean") / 1e6 for r in pts]))
    line(payload_series, "Payload-size sensitivity", "Payload bytes",
         "Throughput (million messages/s)", FIG / "payload_sensitivity.png")

    cap_series = []
    for impl in ("staticflow_manual", "rigtorp", "folly"):
        pts = [r for r in rows if r["suite"] == "capacity" and r["impl"] == impl]
        pts.sort(key=lambda r: int(r["capacity"]))
        cap_series.append((impl, [int(r["capacity"]) for r in pts],
                           [f(r, "throughput_mean") / 1e6 for r in pts]))
    line(cap_series, "Capacity sensitivity", "Usable capacity",
         "Throughput (million messages/s)", FIG / "capacity_sensitivity.png")

    fig, ax = plt.subplots(figsize=(8.5, 4.8))
    for r in rows:
        if r["suite"] in ("external_throughput", "ablation", "tuned_eval_copy", "tuned_eval_batch64"):
            ax.scatter(f(r, "p99_mean"), f(r, "throughput_mean") / 1e6, label=r["impl"] + "/" + r["suite"])
    ax.set_title("Throughput-latency observations")
    ax.set_xlabel("p99 latency (ns)")
    ax.set_ylabel("Throughput (million messages/s)")
    fig.tight_layout()
    fig.savefig(FIG / "pareto_frontier.png", dpi=160)
    plt.close(fig)

    tuned = [r for r in rows if r["suite"] == "tuned_eval_batch64"]
    if tuned:
        tuned.sort(key=lambda r: -f(r, "throughput_mean"))
        bar(tuned, "Default vs manual vs autotuned vs competitors, batch 64",
            "Throughput (million messages/s)", FIG / "default_vs_autotuned.png")

    arch = FIG / "architecture_arm64.png"
    bar(ext, "Native ARM64 Apple M1 saturated throughput",
        "Throughput (million messages/s)", arch)
    print(FIG)


if __name__ == "__main__":
    main()
