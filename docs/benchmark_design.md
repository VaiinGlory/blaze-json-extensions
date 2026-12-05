# Benchmark Design - Incremental Validation Savings

This document outlines the benchmark experiment design to evaluate the effectiveness of the Incremental Validation prototype across different document sizes and update scopes.

---

## 1. Benchmark Scenarios

### Scenario A: Small JSON Document
* **Instance Type:** Simple User Profile (~3 keys)
  ```json
  {
    "name": "Alice",
    "age": 30,
    "email": "alice@example.com"
  }
  ```
* **Schema Constraints:** Type checks for each property, format check on `email`.
* **Update Points:**
  1. Root-level update: `""`
  2. Leaf-property update: `"/age"`

### Scenario B: Medium JSON Document
* **Instance Type:** Catalog Product with Nested Objects and Arrays (~10 keys, 2 levels)
  ```json
  {
    "id": "prod-1001",
    "name": "Ergonomic Desk",
    "price": 299.99,
    "tags": ["furniture", "office", "desk"],
    "dimensions": {
      "width": 120,
      "height": 75,
      "depth": 60
    }
  }
  ```
* **Schema Constraints:** String regex on ID, number bounds on price, array validation for tags, and numerical limits on dimensions width/height/depth.
* **Update Points:**
  1. Root-level update: `""`
  2. Leaf-property update: `"/name"`
  3. Deep nested update: `"/dimensions/height"`

### Scenario C: Large JSON Document
* **Instance Type:** User Event Log (~100 items in a nested array, 3 levels)
  ```json
  {
    "user_id": "usr-882",
    "events": [
      { "timestamp": "2026-06-04T12:00:00Z", "type": "click", "payload": { "element": "btn-submit" } },
      { "timestamp": "2026-06-04T12:01:15Z", "type": "view", "payload": { "page": "dashboard" } }
      // ... 100 identical structure objects
    ]
  }
  ```
* **Schema Constraints:** Root ID format, array size validation, structural validation of all event items, payload validations.
* **Update Points:**
  1. Root-level update: `""`
  2. Leaf-property update: `"/user_id"`
  3. Deep nested update: `"/events/42/payload/page"`

---

## 2. Expected Metrics & Observations

| Document Size | Update Location | Affected Paths | Unaffected Paths | Affected Inst. | Unaffected Inst. | Skip Ratio (Est.) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Small** | Root (`""`) | `/`, `/name`, `/age`, `/email` | None | All | 0 | **0.00** |
| **Small** | Leaf (`"/age"`) | `/`, `/age` | `/name`, `/email` | ~4 | ~6 | **~0.60** |
| **Medium** | Root (`""`) | All | None | All | 0 | **0.00** |
| **Medium** | Leaf (`"/name"`) | `/`, `/name` | `/id`, `/price`, `/tags`, `/dimensions`, `/dimensions/*` | ~4 | ~12 | **~0.75** |
| **Medium** | Deep (`"/dimensions/height"`) | `/`, `/dimensions`, `/dimensions/height` | `/id`, `/name`, `/price`, `/tags`, `/dimensions/width`, `/dimensions/depth` | ~6 | ~10 | **~0.62** |
| **Large** | Root (`""`) | All | None | All | 0 | **0.00** |
| **Large** | Leaf (`"/user_id"`) | `/`, `/user_id` | `/events`, `/events/*` (all items) | ~4 | ~800+ | **> 0.99** |
| **Large** | Deep (`"/events/42/.../page"`) | `/`, `/events`, `/events/42`, `/events/42/payload`, `/events/42/payload/page` | `/user_id`, and `/events/i` for $i \neq 42$ | ~15 | ~800+ | **> 0.98** |

---

## 3. Key Analytical Takeaways

1. **Root-Level Changes:** Changing the root or executing structural modifications (such as type checks) requires full evaluation because it resides at the parent of all paths. Thus, the skip ratio is always `0%`.
2. **Deep Updates on Arrays of Objects (Scale Effect):** Estimated savings increase with document size and locality of the update. Modifying a single property of one item inside a 100-item array preserves all other 99 elements as completely unaffected, yielding **>98% skip ratios**. This highlights the performance potential of incremental validation for telemetry, config updates, and transaction logging systems.
