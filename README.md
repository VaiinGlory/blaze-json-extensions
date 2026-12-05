# Blaze JSON Schema Validator — Parallel & Incremental Extensions

This repository extends the [`sourcemeta/blaze`](https://github.com/sourcemeta/blaze) C++20 JSON Schema validator with two independent performance & analysis extensions developed as a Database Management System project:

1. **Extension 1: Thread-Pool Parallel Validation** — parallelizes batch validation of independent JSON instances against a shared read-only compiled schema `Template` using thread-local `Evaluator` instances.
2. **Extension 2: Incremental Validation Analysis Framework** — instruments `Evaluator` execution to map JSON Pointer locations to executed DSL instructions, performs bidirectional prefix-overlap analysis after a localized document update, and estimates potential instruction skip ratios.

> **Full Project Report:** [docs/DBMS_Report.pdf](docs/DBMS_Report.pdf)  
> **Upstream Blaze Documentation:** [README.markdown](README.markdown)

---

## Authors

Ritam, Saksham, Somesh Biswas, Aklanta Borah, Aayush

---

## Repository Additions & Structure

### Extension 1 — Thread-Pool Parallel Validation
- [`src/evaluator/include/sourcemeta/blaze/evaluator_thread_pool.h`](src/evaluator/include/sourcemeta/blaze/evaluator_thread_pool.h): Header-only singleton `sourcemeta::blaze::EvaluatorThreadPool` backed by `std::thread`, a mutex/condition-variable task queue, `submit()` returning `std::future`, `hardware_concurrency() - 1` worker sizing, and atomic instrumentation counters (`tasks_scheduled()`, `tasks_completed()`, `active_workers()`, `idle_workers()`).
- [`benchmark/e2e/simple_runner.cc`](benchmark/e2e/simple_runner.cc): Standalone batch runner that compiles a schema once, loads JSONL instances, partitions them into fixed chunks across worker threads, and validates each chunk using a thread-local `sourcemeta::blaze::Evaluator`.

### Extension 2 — Incremental Validation Analysis Framework
- [`src/evaluator/include/sourcemeta/blaze/evaluator.h`](src/evaluator/include/sourcemeta/blaze/evaluator.h):
  - `execution_log`: Maps absolute instance `sourcemeta::core::Pointer` paths to executed `InstructionIndex` values.
  - `validate_and_instrument(schema, instance)`: Runs validation with an `EvaluationType::Pre` callback to populate `execution_log` without altering validation behavior.
  - `PathAnalysis` & `analyze_affected_paths(changed_path)`: Partitions logged paths into `affected` and `unaffected` using bidirectional prefix matching (`p.starts_with(changed_path) || changed_path.starts_with(p)`).
  - `SavingsEstimate` & `estimate_incremental_savings(changed_path)`: Computes affected/unaffected instruction counts and the estimated `skip_ratio`.
- [`test/evaluator/evaluator_test.cc`](test/evaluator/evaluator_test.cc): Unit tests (`validate_and_instrument`, `analyze_affected_paths`, `estimate_incremental_savings`, and `incremental_benchmark`).
- [`run_benchmarks.cpp`](run_benchmarks.cpp): Standalone benchmark driver covering small, medium, and large (100-item array) documents.
- Build & codegen helpers for Windows/MinGW & MSVC: [`build_runner_mingw.py`](build_runner_mingw.py), [`build_runner.py`](build_runner.py), [`build_codegen.py`](build_codegen.py), [`generate_resolver.py`](generate_resolver.py).

### Reports & Documentation
- [`docs/DBMS_Report.pdf`](docs/DBMS_Report.pdf) — Final combined project report.
- [`docs/blaze-threadpool-report.pdf`](docs/blaze-threadpool-report.pdf) — Thread-pool implementation and 41-dataset benchmark report.
- [`docs/implementation_summary.md`](docs/implementation_summary.md) — Architecture & API overview of the incremental validation prototype.
- [`docs/benchmark_design.md`](docs/benchmark_design.md) — Benchmark scenarios and expected metrics.
- [`docs/implementation_plan.md`](docs/implementation_plan.md) — Milestone 3A dry-run savings plan.

---

## Summary of Benchmark Results

### Thread-Pool Parallel Validation (41 E2E Datasets)
- **Datasets compared:** 41 (16 faster, 15 slower, 10 roughly equal)
- **Mean / Median speedup:** `1.0016x` / `1.0031x`
- **Top speedups:** `helm-chart-lock` (`1.142x`, +12.46%), `cypress` (`1.127x`, +11.24%), `tmuxinator` (`1.101x`, +9.18%), `pulumi` (`1.094x`, +8.56%), `babelrc` (`1.089x`, +8.16%)
- **Largest slowdowns:** `lerna` (`0.792x`, -26.33%), `stale` (`0.856x`, -16.83%), `jasmine` (`0.930x`, -7.53%)

### Incremental Validation Analysis (Dry-Run Skip Ratios)
| Document | Update Path | Affected Paths | Estimated Skip Ratio |
| :--- | :--- | :---: | :---: |
| Small user profile | `/age` | 2 | ~60% |
| Medium product | `/name` | 2 | ~75% |
| Medium product | `/dimensions/height` | 3 | ~62.5% |
| Large event log (100 events) | `/events/42/payload/page` | 5 | >98% |

---

## Building & Running

### Standard CMake Build (Linux / macOS / MSVC with C++20/23)
```bash
cmake -B build -DBLAZE_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### Standalone Incremental Benchmark (Windows MinGW / MSVC)
```bash
python generate_resolver.py
python build_codegen.py
python build_runner_mingw.py   # or python build_runner.py for MSVC
```
