#include <sourcemeta/blaze/bundle.h>
#include <sourcemeta/blaze/compiler.h>
#include <sourcemeta/blaze/evaluator.h>
#include <sourcemeta/blaze/foundation.h>
#include <sourcemeta/blaze/frame.h>
#include <sourcemeta/core/json.h>

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

static void
run_benchmark_scenario(const std::string &doc_name, const std::string &loc_name,
                       const sourcemeta::blaze::Template &compiled_schema,
                       const sourcemeta::core::JSON &instance,
                       const sourcemeta::core::Pointer &changed_path) {
  sourcemeta::blaze::Evaluator evaluator;
  evaluator.validate_and_instrument(compiled_schema, instance);

  const auto estimate = evaluator.estimate_incremental_savings(changed_path);
  const auto analysis = evaluator.analyze_affected_paths(changed_path);

  std::cout << "\n========================================\n";
  std::cout << "Document: " << doc_name << " | Update: " << loc_name << "\n";
  std::cout << "----------------------------------------\n";

  std::cout << "Affected Paths (" << estimate.affected_paths_count << "):\n";
  for (const auto &p : analysis.affected) {
    std::cout << "  - \"" << sourcemeta::core::to_string(p) << "\"\n";
  }

  std::cout << "Unaffected Paths (" << estimate.unaffected_paths_count
            << "):\n";
  for (const auto &p : analysis.unaffected) {
    std::cout << "  - \"" << sourcemeta::core::to_string(p) << "\"\n";
  }

  std::cout << "Metrics:\n";
  std::cout << "  - Affected Instructions:   "
            << estimate.affected_instructions_count << "\n";
  std::cout << "  - Unaffected Instructions: "
            << estimate.unaffected_instructions_count << "\n";
  std::cout << "  - Total Instructions:      "
            << estimate.total_instructions_count << "\n";
  std::cout << "  - Skip Ratio:              " << estimate.skip_ratio << "\n";
}

int main() {
  // 1. Small JSON Document
  const sourcemeta::core::JSON schema_small{
      sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "type": "string" },
      "age": { "type": "integer" },
      "email": { "type": "string" }
    }
  })JSON")};
  const auto compiled_small =
      sourcemeta::blaze::compile(schema_small, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 sourcemeta::blaze::Mode::Exhaustive);
  const sourcemeta::core::JSON instance_small{
      sourcemeta::core::parse_json(R"JSON({
    "name": "Alice",
    "age": 30,
    "email": "alice@example.com"
  })JSON")};

  run_benchmark_scenario("Small", "Root", compiled_small, instance_small,
                         sourcemeta::core::Pointer{});
  run_benchmark_scenario("Small", "Leaf (age)", compiled_small, instance_small,
                         sourcemeta::core::Pointer{"age"});

  // 2. Medium JSON Document
  const sourcemeta::core::JSON schema_medium{
      sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "id": { "type": "string" },
      "name": { "type": "string" },
      "price": { "type": "number" },
      "tags": {
        "type": "array",
        "items": { "type": "string" }
      },
      "dimensions": {
        "type": "object",
        "properties": {
          "width": { "type": "number" },
          "height": { "type": "number" },
          "depth": { "type": "number" }
        }
      }
    }
  })JSON")};
  const auto compiled_medium = sourcemeta::blaze::compile(
      schema_medium, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler,
      sourcemeta::blaze::Mode::Exhaustive);
  const sourcemeta::core::JSON instance_medium{
      sourcemeta::core::parse_json(R"JSON({
    "id": "prod-1001",
    "name": "Ergonomic Desk",
    "price": 299.99,
    "tags": ["furniture", "office", "desk"],
    "dimensions": {
      "width": 120,
      "height": 75,
      "depth": 60
    }
  })JSON")};

  run_benchmark_scenario("Medium", "Root", compiled_medium, instance_medium,
                         sourcemeta::core::Pointer{});
  run_benchmark_scenario("Medium", "Leaf (name)", compiled_medium,
                         instance_medium, sourcemeta::core::Pointer{"name"});
  run_benchmark_scenario("Medium", "Deep Nested (dimensions/height)",
                         compiled_medium, instance_medium,
                         sourcemeta::core::Pointer{"dimensions", "height"});

  // 3. Large JSON Document
  const sourcemeta::core::JSON schema_large{
      sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "user_id": { "type": "string" },
      "events": {
        "type": "array",
        "items": {
          "type": "object",
          "properties": {
            "timestamp": { "type": "string" },
            "type": { "type": "string" },
            "payload": {
              "type": "object",
              "properties": {
                "page": { "type": "string" },
                "element": { "type": "string" }
              }
            }
          }
        }
      }
    }
  })JSON")};
  const auto compiled_large =
      sourcemeta::blaze::compile(schema_large, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 sourcemeta::blaze::Mode::Exhaustive);

  // Construct events array with 100 items dynamically
  auto events_array = sourcemeta::core::JSON::make_array();
  const sourcemeta::core::JSON event_item{sourcemeta::core::parse_json(R"JSON({
    "timestamp": "2026-06-04T12:00:00Z",
    "type": "click",
    "payload": {
      "element": "btn-submit"
    }
  })JSON")};
  for (std::size_t i = 0; i < 100; ++i) {
    events_array.push_back(event_item);
  }

  auto instance_large = sourcemeta::core::JSON::make_object();
  instance_large.assign_assume_new("user_id",
                                   sourcemeta::core::JSON{"usr-882"});
  instance_large.assign_assume_new("events", std::move(events_array));

  run_benchmark_scenario("Large", "Root", compiled_large, instance_large,
                         sourcemeta::core::Pointer{});
  run_benchmark_scenario("Large", "Leaf (user_id)", compiled_large,
                         instance_large, sourcemeta::core::Pointer{"user_id"});
  run_benchmark_scenario(
      "Large", "Deep Nested (events/42/payload/page)", compiled_large,
      instance_large,
      sourcemeta::core::Pointer{"events", 42, "payload", "page"});

  return 0;
}
