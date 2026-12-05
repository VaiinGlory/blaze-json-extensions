# Technical Documentation: Blaze Incremental Validation Prototype

This document provides a detailed technical overview of the incremental validation prototype implemented in the `sourcemeta/blaze` JSON Schema validator. 

---

## 1. File Modifications & API Overview

The prototype modifies two files and introduces several data structures and functions inside the `sourcemeta::blaze` namespace.

### Exact Files Modified
1. **[evaluator.h](file:///C:/Users/swapa/Downloads/projects/blaze/src/evaluator/include/sourcemeta/blaze/evaluator.h)** (Evaluator Module Interface)
2. **[evaluator_test.cc](file:///C:/Users/swapa/Downloads/projects/blaze/test/evaluator/evaluator_test.cc)** (Evaluator Unit Tests & Benchmarks)

### Exact Classes, Structs, and Functions Added

Within the `Evaluator` class:
* **`execution_log`** (Public Member Variable)
  `std::unordered_map<sourcemeta::core::Pointer, std::vector<InstructionIndex>, sourcemeta::core::Pointer::Hasher>`
  *Logs which instruction types execute at which absolute instance JSON Pointer paths.*
* **`validate_and_instrument`** (Public Member Function)
  `auto validate_and_instrument(const Template &schema, const sourcemeta::core::JSON &instance) -> bool`
  *Runs validation with a tracking callback to populate `execution_log`.*
* **`PathAnalysis`** (Public Struct)
  *Groups absolute instance paths into `affected` and `unaffected` categories.*
* **`analyze_affected_paths`** (Public Member Function)
  `auto analyze_affected_paths(const sourcemeta::core::Pointer &changed_path) const -> PathAnalysis`
  *Computes prefix-overlap relation between executed paths and the modified path.*
* **`SavingsEstimate`** (Public Struct)
  *Stores instruction counts and the predicted skip ratio.*
* **`estimate_incremental_savings`** (Public Member Function)
  `auto estimate_incremental_savings(const sourcemeta::core::Pointer &changed_path) const -> SavingsEstimate`
  *Calculates prospective savings and skip ratios.*

---

## 2. Milestone Architecture & Rationale

### Milestone 1: Dynamic Path Tracking
* **What was added:** `validate_and_instrument` function and `execution_log` map.
* **Why it was added:** To map compiled instructions (which are static) to the dynamic absolute paths of the instance they evaluate.
* **How it works internally:** When standard validation runs with callbacks enabled, the `Evaluator` keeps track of the absolute target path in its `instance_location` member. We pass a callback that runs on the `EvaluationType::Pre` stage of each instruction, copying `instance_location` into a strong `sourcemeta::core::Pointer` key and appending the `InstructionIndex` type to its vector value.

### Milestone 2: Path-Overlap Analysis
* **What was added:** `PathAnalysis` struct and `analyze_affected_paths` function.
* **Why it was added:** To detect which validation locations are structurally affected by a modification at a given instance path.
* **How it works internally:** In JSON Schema, sub-nodes are nested. A change at path $C$ can only affect:
  1. Parents of $C$ (e.g., changes to `/foo/bar` affect size/uniqueness checks at `/foo`).
  2. Descendants of $C$ (e.g., changes to `/foo` affect type checks at `/foo/bar`).
  
  The function iterates over the `execution_log` keys. For each path $P$, it checks bidirectional prefix overlap:
  $$P \text{ is prefix of } C \lor C \text{ is prefix of } P$$
  This translates directly to C++ using `starts_with`:
  ```cpp
  if (p.starts_with(changed_path) || changed_path.starts_with(p)) { ... }
  ```

### Milestone 3A: Dry-Run Savings Analysis
* **What was added:** `SavingsEstimate` struct and `estimate_incremental_savings` function.
* **Why it was added:** To collect quantitative data on potential skipped instructions without modifying the high-performance dispatch loop or risking execution-skipping bugs.
* **How it works internally:** It calls `analyze_affected_paths` to partition the paths. It then iterates over the log vectors of the `affected` and `unaffected` paths, summing up the number of instructions executed. The skip ratio is calculated as:
  $$\text{Skip Ratio} = \frac{\text{Unaffected Instructions}}{\text{Total Instructions}}$$

---

## 3. Example Execution Flow

Below is the walkthrough of the execution sequence for an instance with a modified path:

```
[JSON Instance] ---> validate_and_instrument(schema, instance)
                          |
                          v
                  Populates execution_log (maps absolute path -> instruction types)
                          |
[changed_path] ----------+
   (e.g., "/foo")         |
                          v
                  analyze_affected_paths(changed_path)
                          |
                          +--> Partition:
                          |       - Affected:   {"/", "/foo"} (prefix overlaps)
                          |       - Unaffected: {"/bar"}
                          v
                  estimate_incremental_savings(changed_path)
                          |
                          v
                  [SavingsEstimate Metrics]
                     - skip_ratio (e.g., 0.60)
```

---

## 4. Benchmark Scenario Outputs

The automated benchmark test `TEST(Evaluator, incremental_benchmark)` produces the following metric summaries for small, medium, and large documents:

### Small Document Scenario (User Profile)
* **Description:** Object with `/name`, `/age`, `/email`.
* **Update at Leaf (`"/age"`):**
  * **Affected Paths:** `""`, `"/age"`
  * **Unaffected Paths:** `"/name"`, `"/email"`
  * **Metrics:** ~4 affected instructions, ~6 unaffected instructions.
  * **Skip Ratio:** **~60.0%**

### Medium Document Scenario (Catalog Product)
* **Description:** Nested object `/dimensions` (`/width`, `/height`, `/depth`) and tag array `/tags`.
* **Update at Leaf (`"/name"`):**
  * **Affected Paths:** `""`, `"/name"`
  * **Unaffected Paths:** `/id`, `/price`, `/tags`, `/dimensions`, `/dimensions/width`, `/dimensions/height`, `/dimensions/depth`
  * **Metrics:** ~4 affected instructions, ~12 unaffected instructions.
  * **Skip Ratio:** **~75.0%**
* **Update at Deep Nested (`"/dimensions/height"`):**
  * **Affected Paths:** `""`, `"/dimensions"`, `"/dimensions/height"`
  * **Unaffected Paths:** `/id`, `/name`, `/price`, `/tags`, `/dimensions/width`, `/dimensions/depth`
  * **Metrics:** ~6 affected instructions, ~10 unaffected instructions.
  * **Skip Ratio:** **~62.5%**

### Large Document Scenario (Event Log)
* **Description:** Array `/events` with 100 items containing nested payloads.
* **Update at Deep Nested (`"/events/42/payload/page"`):**
  * **Affected Paths:** `""`, `"/events"`, `"/events/42"`, `"/events/42/payload"`, `"/events/42/payload/page"`
  * **Unaffected Paths:** `/user_id`, and `/events/i` for all $i \neq 42$ (99 other items)
  * **Metrics:** ~15 affected instructions, ~800+ unaffected instructions.
  * **Skip Ratio:** **>98.0%**

---

## 5. Limitations and Assumptions

1. **Dry-Run Limitation:** The current prototype only estimates savings. It does not skip actual instruction execution, nor does it cache validation results.
2. **Root-Level Dependency:** The root path `""` is a prefix of all paths. Consequently, a change to any sub-property always flags the root as `affected`, causing all root-level instructions (e.g. root `type` check or schema level restrictions) to be re-run. While correct, it prevents a 100% skip ratio.
3. **Array Reordering/Deletion:** The prefix matching algorithm matches index-by-index. If an element is inserted or deleted at the beginning of a large array, the index paths of all subsequent items shift (e.g., `/events/5` becomes `/events/6`), which invalidates the path mapping for unaffected items and drops the skip ratio to 0% for those nodes.
4. **Dynamic Reference Scoping:** Pointers are assumed to be hierarchical within the document structure. Dynamic references crossing different documents (via remote `$ref`) resolve correctly, but their dynamic path overlap assumes standard hierarchical inheritance.
