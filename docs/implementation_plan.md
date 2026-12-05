# Implementation Plan - Milestone 3A: Incremental Dry-Run Analysis

This plan outlines the design and required modifications for Milestone 3A to measure potential validation savings without modifying core evaluation dispatch logic or bypassing instruction execution.

## Proposed Changes

### Evaluator Module

#### [MODIFY] [evaluator.h](file:///C:/Users/swapa/Downloads/projects/blaze/src/evaluator/include/sourcemeta/blaze/evaluator.h)

- Add a struct `SavingsEstimate` to hold the analysis results:
  ```cpp
  struct SavingsEstimate {
    std::size_t affected_paths_count{0};
    std::size_t unaffected_paths_count{0};
    std::size_t affected_instructions_count{0};
    std::size_t unaffected_instructions_count{0};
    std::size_t total_instructions_count{0};
    double skip_ratio{0.0};
  };
  ```
- Implement the `estimate_incremental_savings` function inside the `Evaluator` class:
  ```cpp
  inline auto estimate_incremental_savings(const sourcemeta::core::Pointer &changed_path) const -> SavingsEstimate {
    SavingsEstimate estimate;
    const auto analysis = this->analyze_affected_paths(changed_path);

    estimate.affected_paths_count = analysis.affected.size();
    estimate.unaffected_paths_count = analysis.unaffected.size();

    for (const auto &path : analysis.affected) {
      const auto match = this->execution_log.find(path);
      if (match != this->execution_log.end()) {
        estimate.affected_instructions_count += match->second.size();
      }
    }

    for (const auto &path : analysis.unaffected) {
      const auto match = this->execution_log.find(path);
      if (match != this->execution_log.end()) {
        estimate.unaffected_instructions_count += match->second.size();
      }
    }

    estimate.total_instructions_count = estimate.affected_instructions_count + estimate.unaffected_instructions_count;
    if (estimate.total_instructions_count > 0) {
      estimate.skip_ratio = static_cast<double>(estimate.unaffected_instructions_count) / estimate.total_instructions_count;
    }

    return estimate;
  }
  ```

---

## Verification Plan

### Automated Tests
- Add a unit test `estimate_incremental_savings` in `test/evaluator/evaluator_test.cc`.
- Verify that when the path `/foo` is updated, the savings estimate accurately counts affected/unaffected instructions and calculates a correct skip ratio.
- Verify that changing the root path leads to a `0.0` skip ratio (no instructions are skipped).
