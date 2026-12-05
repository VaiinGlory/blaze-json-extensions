#include <gtest/gtest.h>

#include <sourcemeta/blaze/bundle.h>
#include <sourcemeta/blaze/compiler.h>
#include <sourcemeta/blaze/evaluator.h>
#include <sourcemeta/blaze/foundation.h>
#include <sourcemeta/blaze/frame.h>

#include <sourcemeta/core/json.h>

#include <algorithm>   // std::find
#include <cstddef>     // std::size_t
#include <iostream>    // std::cout
#include <string>      // std::string
#include <type_traits> // std::is_copy_constructible_v, etc.

#include "evaluator_utils.h"

static auto test_resolver(std::string_view identifier)
    -> std::optional<sourcemeta::core::JSON> {
  if (identifier == "https://example.com/metaschema") {
    return sourcemeta::core::parse_json(R"JSON({
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$id": "https://example.com/metaschema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://example.com/vocab/custom": true
      }
    })JSON");
  } else if (identifier ==
             "https://example.com/metaschema-unsupported-required-vocab") {
    return sourcemeta::core::parse_json(R"JSON({
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$id": "https://example.com/metaschema-unsupported-required-vocab",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://example.com/vocab/unsupported-fictional": true
      }
    })JSON");
  } else if (identifier == "https://example.com/schema") {
    return sourcemeta::core::parse_json(R"JSON({
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$id": "https://example.com/schema",
      "type": "string"
    })JSON");
  } else {
    return sourcemeta::blaze::schema_resolver(identifier);
  }
}

TEST(Evaluator, unknown_vocabulary_required) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://example.com/metaschema"
  })JSON")};

  try {
    sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                               test_resolver,
                               sourcemeta::blaze::default_schema_compiler);
    FAIL() << "The compile function was expected to throw";
  } catch (const sourcemeta::blaze::SchemaVocabularyError &error) {
    EXPECT_EQ(error.uri(), "https://example.com/vocab/custom");
    SUCCEED();
  } catch (const std::exception &) {
    FAIL() << "The compile function was expected to throw a vocabulary error";
  }
}

TEST(Evaluator, without_default_id) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$ref": "schema"
  })JSON")};

  EXPECT_THROW(sourcemeta::blaze::compile(
                   schema, sourcemeta::blaze::schema_walker, test_resolver,
                   sourcemeta::blaze::default_schema_compiler,
                   sourcemeta::blaze::Mode::FastValidation),
               sourcemeta::blaze::SchemaResolutionError);
}

TEST(Evaluator, with_default_id) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$ref": "schema"
  })JSON")};

  const auto compiled_schema{sourcemeta::blaze::compile(
      schema, sourcemeta::blaze::schema_walker, test_resolver,
      sourcemeta::blaze::default_schema_compiler,
      sourcemeta::blaze::Mode::FastValidation, "",
      "https://example.com/default")};

  const sourcemeta::core::JSON instance{"foo"};
  EVALUATE_WITH_TRACE(compiled_schema, instance, 1)
  EXPECT_TRUE(result);
}

TEST(Evaluator, boolean_true) {
  const sourcemeta::core::JSON schema{true};

  const auto compiled_schema{sourcemeta::blaze::compile(
      schema, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler,
      sourcemeta::blaze::Mode::FastValidation,
      "https://json-schema.org/draft/2020-12/schema")};

  const sourcemeta::core::JSON instance{"foo bar"};
  EVALUATE_WITH_TRACE(compiled_schema, instance, 0)
  EXPECT_TRUE(result);
}

TEST(Evaluator, boolean_false) {
  const sourcemeta::core::JSON schema{false};

  const auto compiled_schema{sourcemeta::blaze::compile(
      schema, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler,
      sourcemeta::blaze::Mode::FastValidation,
      "https://json-schema.org/draft/2020-12/schema")};

  const sourcemeta::core::JSON instance{"foo bar"};
  EVALUATE_WITH_TRACE(compiled_schema, instance, 1)
  EXPECT_FALSE(result);

  EVALUATE_TRACE_PRE(0, AssertionFail, "", "", "");
  EVALUATE_TRACE_POST_FAILURE(0, AssertionFail, "", "", "");

  EVALUATE_TRACE_POST_DESCRIBE(
      instance, 0,
      "No instance is expected to succeed against the false schema");
}

TEST(Evaluator, reusable_evaluator) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "http://json-schema.org/draft-04/schema#",
    "type": "string"
  })JSON")};

  const auto compiled_schema{
      sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler)};

  sourcemeta::blaze::Evaluator evaluator;

  const sourcemeta::core::JSON instance_1{"foo bar"};
  EXPECT_TRUE(evaluator.validate(compiled_schema, instance_1));

  const sourcemeta::core::JSON instance_2{"baz"};
  EXPECT_TRUE(evaluator.validate(compiled_schema, instance_2));

  const sourcemeta::core::JSON instance_3{4};
  EXPECT_FALSE(evaluator.validate(compiled_schema, instance_3));

  const sourcemeta::core::JSON instance_4{"qux"};
  EXPECT_TRUE(evaluator.validate(compiled_schema, instance_4));
}

TEST(Evaluator, cross_2012_12_ref_2019_09_without_id) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$ref": "#/$defs/schema",
    "$defs": {
      "schema": {
        "$schema": "https://json-schema.org/draft/2019-09/schema"
      }
    }
  })JSON")};

  const auto compiled_schema{
      sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{"test"};
  EXPECT_TRUE(evaluator.validate(compiled_schema, instance));
}

TEST(Evaluator, explicit_frame) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "allOf": [ { "$ref": "https://json-schema.org/draft/2020-12/schema" } ]
  })JSON")};

  const sourcemeta::core::JSON result{
      sourcemeta::blaze::bundle(schema, sourcemeta::blaze::schema_walker,
                                sourcemeta::blaze::schema_resolver)};
  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::References};
  frame.analyse(result, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver);

  const auto compiled_schema{sourcemeta::blaze::compile(
      result, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler, frame, frame.root())};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{true};
  EXPECT_TRUE(evaluator.validate(compiled_schema, instance));
}

TEST(Evaluator, explicit_frame_locations_only) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "allOf": [ { "$ref": "https://json-schema.org/draft/2020-12/schema" } ]
  })JSON")};

  const sourcemeta::core::JSON result{
      sourcemeta::blaze::bundle(schema, sourcemeta::blaze::schema_walker,
                                sourcemeta::blaze::schema_resolver)};
  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::Locations};
  frame.analyse(result, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver);

  EXPECT_THROW(
      sourcemeta::blaze::compile(result, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 frame, frame.root()),
      sourcemeta::blaze::SchemaReferenceError);
}

TEST(Evaluator, is_annotation) {
  EXPECT_TRUE(sourcemeta::blaze::is_annotation(
      sourcemeta::blaze::InstructionIndex::AnnotationBasenameToParent));
  EXPECT_TRUE(sourcemeta::blaze::is_annotation(
      sourcemeta::blaze::InstructionIndex::AnnotationToParent));
  EXPECT_TRUE(sourcemeta::blaze::is_annotation(
      sourcemeta::blaze::InstructionIndex::AnnotationEmit));
  EXPECT_FALSE(sourcemeta::blaze::is_annotation(
      sourcemeta::blaze::InstructionIndex::AssertionFail));
}

TEST(Evaluator, instruction_copy_constructible) {
  EXPECT_TRUE(std::is_copy_constructible_v<sourcemeta::blaze::Instruction>);
}

TEST(Evaluator, instruction_copy_assignable) {
  EXPECT_TRUE(std::is_copy_assignable_v<sourcemeta::blaze::Instruction>);
}

TEST(Evaluator, instruction_move_constructible) {
  EXPECT_TRUE(std::is_move_constructible_v<sourcemeta::blaze::Instruction>);
}

TEST(Evaluator, instruction_move_assignable) {
  EXPECT_TRUE(std::is_move_assignable_v<sourcemeta::blaze::Instruction>);
}

TEST(Evaluator, invalid_entrypoint_does_not_exist) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string"
  })JSON")};

  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::References};
  frame.analyse(schema, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver);

  try {
    sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                               sourcemeta::blaze::schema_resolver,
                               sourcemeta::blaze::default_schema_compiler,
                               frame, "https://example.com/does-not-exist");
    FAIL() << "The compile function was expected to throw";
  } catch (const sourcemeta::blaze::CompilerInvalidEntryPoint &error) {
    EXPECT_EQ(error.identifier(), "https://example.com/does-not-exist");
    EXPECT_STREQ(error.what(),
                 "The given entry point URI does not exist in the schema");
  }
}

TEST(Evaluator, invalid_entrypoint_not_a_subschema) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "properties": {
      "foo": { "type": "string" }
    }
  })JSON")};

  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::References};
  frame.analyse(schema, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver);

  try {
    sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                               sourcemeta::blaze::schema_resolver,
                               sourcemeta::blaze::default_schema_compiler,
                               frame, "#/properties");
    FAIL() << "The compile function was expected to throw";
  } catch (const sourcemeta::blaze::CompilerInvalidEntryPoint &error) {
    EXPECT_EQ(error.identifier(), "#/properties");
    EXPECT_STREQ(error.what(),
                 "The given entry point URI is not a valid subschema");
  }
}

TEST(Evaluator, unsupported_required_vocabulary) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://example.com/metaschema-unsupported-required-vocab"
  })JSON")};

  try {
    sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                               test_resolver,
                               sourcemeta::blaze::default_schema_compiler);
    FAIL() << "The compile function was expected to throw";
  } catch (const sourcemeta::blaze::SchemaVocabularyError &error) {
    EXPECT_EQ(error.uri(), "https://example.com/vocab/unsupported-fictional");
    SUCCEED();
  } catch (const std::exception &) {
    FAIL() << "The compile function was expected to throw a vocabulary error";
  }
}

TEST(Evaluator,
     unevaluated_properties_with_root_dynamic_anchor_and_default_id) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://example.com/metadata-tree",
    "$dynamicAnchor": "member",
    "unevaluatedProperties": false
  })JSON")};

  const auto bundled{sourcemeta::blaze::bundle(
      schema, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver, "", "https://example.com/default")};

  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::References};
  frame.analyse(bundled, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver, "",
                "https://example.com/default");

  const auto compiled_schema{sourcemeta::blaze::compile(
      bundled, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler, frame, frame.root(),
      sourcemeta::blaze::Mode::FastValidation)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{
      sourcemeta::core::parse_json(R"JSON({ "foo": "bar" })JSON")};
  const auto result{evaluator.validate(compiled_schema, instance)};
  EXPECT_FALSE(result);
}

TEST(Evaluator, unevaluated_items_with_root_dynamic_anchor_and_default_id) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://example.com/metadata-tree",
    "$dynamicAnchor": "member",
    "unevaluatedItems": false
  })JSON")};

  const auto bundled{sourcemeta::blaze::bundle(
      schema, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver, "", "https://example.com/default")};

  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::References};
  frame.analyse(bundled, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver, "",
                "https://example.com/default");

  const auto compiled_schema{sourcemeta::blaze::compile(
      bundled, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler, frame, frame.root(),
      sourcemeta::blaze::Mode::FastValidation)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{
      sourcemeta::core::parse_json(R"JSON([ 1 ])JSON")};
  const auto result{evaluator.validate(compiled_schema, instance)};
  EXPECT_FALSE(result);
}

TEST(Evaluator,
     unevaluated_properties_with_root_recursive_anchor_and_default_id_2019_09) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://example.com/metadata-tree",
    "$recursiveAnchor": true,
    "unevaluatedProperties": false
  })JSON")};

  const auto bundled{sourcemeta::blaze::bundle(
      schema, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver, "", "https://example.com/default")};

  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::References};
  frame.analyse(bundled, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver, "",
                "https://example.com/default");

  const auto compiled_schema{sourcemeta::blaze::compile(
      bundled, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler, frame, frame.root(),
      sourcemeta::blaze::Mode::FastValidation)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{
      sourcemeta::core::parse_json(R"JSON({ "foo": "bar" })JSON")};
  const auto result{evaluator.validate(compiled_schema, instance)};
  EXPECT_FALSE(result);
}

TEST(Evaluator,
     unevaluated_properties_schema_with_root_dynamic_anchor_and_default_id) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://example.com/metadata-tree",
    "$dynamicAnchor": "member",
    "unevaluatedProperties": { "type": "string" }
  })JSON")};

  const auto bundled{sourcemeta::blaze::bundle(
      schema, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver, "", "https://example.com/default")};

  sourcemeta::blaze::SchemaFrame frame{
      sourcemeta::blaze::SchemaFrame::Mode::References};
  frame.analyse(bundled, sourcemeta::blaze::schema_walker,
                sourcemeta::blaze::schema_resolver, "",
                "https://example.com/default");

  const auto compiled_schema{sourcemeta::blaze::compile(
      bundled, sourcemeta::blaze::schema_walker,
      sourcemeta::blaze::schema_resolver,
      sourcemeta::blaze::default_schema_compiler, frame, frame.root(),
      sourcemeta::blaze::Mode::FastValidation)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{
      sourcemeta::core::parse_json(R"JSON({ "foo": "bar" })JSON")};
  const auto result{evaluator.validate(compiled_schema, instance)};
  EXPECT_TRUE(result);
}

// INCREMENTAL VALIDATION PATCH
TEST(Evaluator, validate_and_instrument) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "foo": { "type": "string" },
      "bar": { "type": "integer" }
    }
  })JSON")};

  const auto compiled_schema{
      sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 sourcemeta::blaze::Mode::Exhaustive)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{sourcemeta::core::parse_json(R"JSON({
    "foo": "hello",
    "bar": 42
  })JSON")};

  EXPECT_TRUE(evaluator.validate_and_instrument(compiled_schema, instance));

  // The execution log should record instructions at their absolute instance
  // paths: Root path: "" Property paths: "/foo", "/bar"
  const sourcemeta::core::Pointer root_path{};
  const sourcemeta::core::Pointer foo_path{"foo"};
  const sourcemeta::core::Pointer bar_path{"bar"};

  EXPECT_NE(evaluator.execution_log.find(root_path),
            evaluator.execution_log.end());
  EXPECT_NE(evaluator.execution_log.find(foo_path),
            evaluator.execution_log.end());
  EXPECT_NE(evaluator.execution_log.find(bar_path),
            evaluator.execution_log.end());

  // Confirm we have type checks logged
  const auto &root_instructions = evaluator.execution_log.at(root_path);
  EXPECT_FALSE(root_instructions.empty());

  const auto &foo_instructions = evaluator.execution_log.at(foo_path);
  EXPECT_FALSE(foo_instructions.empty());

  const auto &bar_instructions = evaluator.execution_log.at(bar_path);
  EXPECT_FALSE(bar_instructions.empty());
}

// INCREMENTAL VALIDATION PATCH
TEST(Evaluator, analyze_affected_paths) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "foo": { "type": "string" },
      "bar": { "type": "integer" }
    }
  })JSON")};

  const auto compiled_schema{
      sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 sourcemeta::blaze::Mode::Exhaustive)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{sourcemeta::core::parse_json(R"JSON({
    "foo": "hello",
    "bar": 42
  })JSON")};

  evaluator.validate_and_instrument(compiled_schema, instance);

  const sourcemeta::core::Pointer root_path{};
  const sourcemeta::core::Pointer foo_path{"foo"};
  const sourcemeta::core::Pointer bar_path{"bar"};

  // Scenario 1: change at "/foo"
  {
    const auto analysis = evaluator.analyze_affected_paths(foo_path);

    // "/foo" and "/" are affected
    EXPECT_NE(
        std::find(analysis.affected.begin(), analysis.affected.end(), foo_path),
        analysis.affected.end());
    EXPECT_NE(std::find(analysis.affected.begin(), analysis.affected.end(),
                        root_path),
              analysis.affected.end());

    // "/bar" is unaffected
    EXPECT_EQ(
        std::find(analysis.affected.begin(), analysis.affected.end(), bar_path),
        analysis.affected.end());
    EXPECT_NE(std::find(analysis.unaffected.begin(), analysis.unaffected.end(),
                        bar_path),
              analysis.unaffected.end());
  }

  // Scenario 2: change at root "" (affects all paths)
  {
    const auto analysis = evaluator.analyze_affected_paths(root_path);

    EXPECT_NE(
        std::find(analysis.affected.begin(), analysis.affected.end(), foo_path),
        analysis.affected.end());
    EXPECT_NE(
        std::find(analysis.affected.begin(), analysis.affected.end(), bar_path),
        analysis.affected.end());
    EXPECT_NE(std::find(analysis.affected.begin(), analysis.affected.end(),
                        root_path),
              analysis.affected.end());

    EXPECT_TRUE(analysis.unaffected.empty());
  }
}

// INCREMENTAL VALIDATION PATCH
TEST(Evaluator, estimate_incremental_savings) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "foo": { "type": "string" },
      "bar": { "type": "integer" }
    }
  })JSON")};

  const auto compiled_schema{
      sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 sourcemeta::blaze::Mode::Exhaustive)};

  sourcemeta::blaze::Evaluator evaluator;
  const sourcemeta::core::JSON instance{sourcemeta::core::parse_json(R"JSON({
    "foo": "hello",
    "bar": 42
  })JSON")};

  evaluator.validate_and_instrument(compiled_schema, instance);

  const sourcemeta::core::Pointer root_path{};
  const sourcemeta::core::Pointer foo_path{"foo"};
  const sourcemeta::core::Pointer bar_path{"bar"};

  // Scenario 1: change at "/foo"
  {
    const auto estimate = evaluator.estimate_incremental_savings(foo_path);

    // Total instructions should be greater than 0
    EXPECT_GT(estimate.total_instructions_count, std::size_t{0});
    EXPECT_EQ(estimate.affected_paths_count, std::size_t{2}); // "/" and "/foo"
    EXPECT_EQ(estimate.unaffected_paths_count, std::size_t{1}); // "/bar"

    // Affected + Unaffected = Total
    EXPECT_EQ(estimate.affected_instructions_count +
                  estimate.unaffected_instructions_count,
              estimate.total_instructions_count);

    // Skip ratio should be between 0.0 and 1.0 (exclusive since some
    // instructions are affected)
    EXPECT_GT(estimate.skip_ratio, 0.0);
    EXPECT_LT(estimate.skip_ratio, 1.0);
  }

  // Scenario 2: change at root ""
  {
    const auto estimate = evaluator.estimate_incremental_savings(root_path);

    // Changing root affects all paths
    EXPECT_EQ(estimate.affected_paths_count,
              std::size_t{3}); // "/", "/foo", "/bar"
    EXPECT_EQ(estimate.unaffected_paths_count, std::size_t{0});
    EXPECT_EQ(estimate.affected_instructions_count,
              estimate.total_instructions_count);
    EXPECT_DOUBLE_EQ(estimate.skip_ratio, 0.0);
  }
}

// INCREMENTAL VALIDATION PATCH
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

TEST(Evaluator, incremental_benchmark) {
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
}
// INCREMENTAL VALIDATION PATCH
