# Reproducing Stage 10 measurements

These commands reproduce the recorded Apple M1 ARM64 evaluation.

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release -j
ctest --test-dir build-release --output-on-failure

cmake -S . -B build-bench -DCMAKE_BUILD_TYPE=Release
cmake --build build-bench -j --target spsc_bench spsc_autotune test_external_queues

python3 scripts/record_environment.py
python3 scripts/run_stage10.py --trials 5 --seed 20261227
./build-bench/spsc_autotune --capacity 1024 --payload 64 --workload saturated \
  --trials 2 --warmup 0.03 --measure 0.08 --objective throughput
cmake --build build-bench -j --target spsc_bench
python3 scripts/run_stage10.py --trials 5 --seed 20261228 --eval-tuned --append
python3 scripts/process_results.py
python3 scripts/plot_results.py
```

The second `run_stage10.py --eval-tuned --append` invocation also re-ran the
original matrix, so several suites contain 10 trials. Tuning measurements and
the later independent evaluation used different seeds.

Sanitizer and Relacy correctness builds stay separate from these optimized
performance runs.
