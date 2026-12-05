#include <sourcemeta/blaze/foundation.h>

#include <cstdint> // std::uint8_t

enum class KnownSchema : std::uint8_t {
  JSONSCHEMA_2020_12,
  HYPERSCHEMA_2020_12,
  JSONSCHEMA_2020_12_APPLICATOR,
  JSONSCHEMA_2020_12_CONTENT,
  JSONSCHEMA_2020_12_CORE,
  JSONSCHEMA_2020_12_FORMAT_ANNOTATION,
  JSONSCHEMA_2020_12_FORMAT_ASSERTION,
  JSONSCHEMA_2020_12_HYPER_SCHEMA,
  JSONSCHEMA_2020_12_META_DATA,
  JSONSCHEMA_2020_12_UNEVALUATED,
  JSONSCHEMA_2020_12_VALIDATION,
  LINKS_2020_12,
  JSONSCHEMA_2020_12_OUTPUT,

  JSONSCHEMA_2019_09,
  HYPERSCHEMA_2019_09,
  JSONSCHEMA_2019_09_APPLICATOR,
  JSONSCHEMA_2019_09_CONTENT,
  JSONSCHEMA_2019_09_CORE,
  JSONSCHEMA_2019_09_FORMAT,
  JSONSCHEMA_2019_09_HYPER_SCHEMA,
  JSONSCHEMA_2019_09_META_DATA,
  JSONSCHEMA_2019_09_VALIDATION,
  LINKS_2019_09,
  JSONSCHEMA_2019_09_OUTPUT,
  HYPERSCHEMA_2019_09_OUTPUT,

  JSONSCHEMA_DRAFT7,
  HYPERSCHEMA_DRAFT7,
  LINKS_DRAFT7,
  HYPERSCHEMA_DRAFT7_OUTPUT,

  JSONSCHEMA_DRAFT6,
  HYPERSCHEMA_DRAFT6,
  LINKS_DRAFT6,

  JSONSCHEMA_DRAFT4,
  HYPERSCHEMA_DRAFT4,
  LINKS_DRAFT4,

  JSONSCHEMA_DRAFT3,
  HYPERSCHEMA_DRAFT3,
  LINKS_DRAFT3,
  JSON_REF_DRAFT3,

  JSONSCHEMA_DRAFT2,
  HYPERSCHEMA_DRAFT2,
  LINKS_DRAFT2,
  JSON_REF_DRAFT2,

  JSONSCHEMA_DRAFT1,
  HYPERSCHEMA_DRAFT1,
  LINKS_DRAFT1,
  JSON_REF_DRAFT1,

  JSONSCHEMA_DRAFT0,
  HYPERSCHEMA_DRAFT0,
  LINKS_DRAFT0,
  JSON_REF_DRAFT0,

  OAS_3_2_DIALECT_2025_09_17,
  OAS_3_2_META_2025_09_17,

  OAS_3_1_DIALECT_BASE,
  OAS_3_1_META_BASE,

  UNKNOWN
};

static auto parse_identifier(const std::string_view identifier) -> KnownSchema {
  // JSON Schema 2020-12
  if (identifier == "https://json-schema.org/draft/2020-12/schema" ||
      identifier == "https://json-schema.org/draft/2020-12/schema#" ||
      identifier == "http://json-schema.org/draft/2020-12/schema" ||
      identifier == "http://json-schema.org/draft/2020-12/schema#") {
    return KnownSchema::JSONSCHEMA_2020_12;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/hyper-schema" ||
             identifier ==
                 "https://json-schema.org/draft/2020-12/hyper-schema#" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/hyper-schema" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/hyper-schema#") {
    return KnownSchema::HYPERSCHEMA_2020_12;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/meta/applicator" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/meta/applicator") {
    return KnownSchema::JSONSCHEMA_2020_12_APPLICATOR;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/meta/content" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/meta/content") {
    return KnownSchema::JSONSCHEMA_2020_12_CONTENT;
  } else if (identifier == "https://json-schema.org/draft/2020-12/meta/core" ||
             identifier == "http://json-schema.org/draft/2020-12/meta/core") {
    return KnownSchema::JSONSCHEMA_2020_12_CORE;
  } else if (
      identifier ==
          "https://json-schema.org/draft/2020-12/meta/format-annotation" ||
      identifier ==
          "http://json-schema.org/draft/2020-12/meta/format-annotation") {
    return KnownSchema::JSONSCHEMA_2020_12_FORMAT_ANNOTATION;
  } else if (identifier == "https://json-schema.org/draft/2020-12/meta/"
                           "format-assertion" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/meta/format-assertion") {
    return KnownSchema::JSONSCHEMA_2020_12_FORMAT_ASSERTION;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/meta/hyper-schema" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/meta/hyper-schema") {
    return KnownSchema::JSONSCHEMA_2020_12_HYPER_SCHEMA;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/meta/meta-data" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/meta/meta-data") {
    return KnownSchema::JSONSCHEMA_2020_12_META_DATA;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/meta/unevaluated" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/meta/unevaluated") {
    return KnownSchema::JSONSCHEMA_2020_12_UNEVALUATED;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/meta/validation" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/meta/validation") {
    return KnownSchema::JSONSCHEMA_2020_12_VALIDATION;
  } else if (identifier == "https://json-schema.org/draft/2020-12/links" ||
             identifier == "http://json-schema.org/draft/2020-12/links") {
    return KnownSchema::LINKS_2020_12;
  } else if (identifier ==
                 "https://json-schema.org/draft/2020-12/output/schema" ||
             identifier ==
                 "http://json-schema.org/draft/2020-12/output/schema") {
    return KnownSchema::JSONSCHEMA_2020_12_OUTPUT;

    // JSON Schema 2019-09
  } else if (identifier == "https://json-schema.org/draft/2019-09/schema" ||
             identifier == "https://json-schema.org/draft/2019-09/schema#" ||
             identifier == "http://json-schema.org/draft/2019-09/schema" ||
             identifier == "http://json-schema.org/draft/2019-09/schema#") {
    return KnownSchema::JSONSCHEMA_2019_09;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/hyper-schema" ||
             identifier ==
                 "https://json-schema.org/draft/2019-09/hyper-schema#" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/hyper-schema" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/hyper-schema#") {
    return KnownSchema::HYPERSCHEMA_2019_09;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/meta/applicator" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/meta/applicator") {
    return KnownSchema::JSONSCHEMA_2019_09_APPLICATOR;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/meta/content" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/meta/content") {
    return KnownSchema::JSONSCHEMA_2019_09_CONTENT;
  } else if (identifier == "https://json-schema.org/draft/2019-09/meta/core" ||
             identifier == "http://json-schema.org/draft/2019-09/meta/core") {
    return KnownSchema::JSONSCHEMA_2019_09_CORE;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/meta/format" ||
             identifier == "http://json-schema.org/draft/2019-09/meta/format") {
    return KnownSchema::JSONSCHEMA_2019_09_FORMAT;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/meta/hyper-schema" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/meta/hyper-schema") {
    return KnownSchema::JSONSCHEMA_2019_09_HYPER_SCHEMA;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/meta/meta-data" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/meta/meta-data") {
    return KnownSchema::JSONSCHEMA_2019_09_META_DATA;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/meta/validation" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/meta/validation") {
    return KnownSchema::JSONSCHEMA_2019_09_VALIDATION;
  } else if (identifier == "https://json-schema.org/draft/2019-09/links" ||
             identifier == "http://json-schema.org/draft/2019-09/links") {
    return KnownSchema::LINKS_2019_09;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/output/schema" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/output/schema") {
    return KnownSchema::JSONSCHEMA_2019_09_OUTPUT;
  } else if (identifier ==
                 "https://json-schema.org/draft/2019-09/output/hyper-schema" ||
             identifier ==
                 "http://json-schema.org/draft/2019-09/output/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_2019_09_OUTPUT;

    // JSON Schema Draft7
  } else if (identifier == "http://json-schema.org/draft-07/schema#" ||
             identifier == "http://json-schema.org/draft-07/schema" ||
             identifier == "https://json-schema.org/draft-07/schema#" ||
             identifier == "https://json-schema.org/draft-07/schema") {
    return KnownSchema::JSONSCHEMA_DRAFT7;
  } else if (identifier == "http://json-schema.org/draft-07/hyper-schema#" ||
             identifier == "http://json-schema.org/draft-07/hyper-schema" ||
             identifier == "https://json-schema.org/draft-07/hyper-schema#" ||
             identifier == "https://json-schema.org/draft-07/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_DRAFT7;
  } else if (identifier == "http://json-schema.org/draft-07/links#" ||
             identifier == "http://json-schema.org/draft-07/links" ||
             identifier == "https://json-schema.org/draft-07/links#" ||
             identifier == "https://json-schema.org/draft-07/links") {
    return KnownSchema::LINKS_DRAFT7;
  } else if (identifier ==
                 "http://json-schema.org/draft-07/hyper-schema-output" ||
             identifier ==
                 "https://json-schema.org/draft-07/hyper-schema-output") {
    return KnownSchema::HYPERSCHEMA_DRAFT7_OUTPUT;

    // JSON Schema Draft6
  } else if (identifier == "http://json-schema.org/draft-06/schema#" ||
             identifier == "http://json-schema.org/draft-06/schema" ||
             identifier == "https://json-schema.org/draft-06/schema#" ||
             identifier == "https://json-schema.org/draft-06/schema") {
    return KnownSchema::JSONSCHEMA_DRAFT6;
  } else if (identifier == "http://json-schema.org/draft-06/hyper-schema#" ||
             identifier == "http://json-schema.org/draft-06/hyper-schema" ||
             identifier == "https://json-schema.org/draft-06/hyper-schema#" ||
             identifier == "https://json-schema.org/draft-06/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_DRAFT6;
  } else if (identifier == "http://json-schema.org/draft-06/links#" ||
             identifier == "http://json-schema.org/draft-06/links" ||
             identifier == "https://json-schema.org/draft-06/links#" ||
             identifier == "https://json-schema.org/draft-06/links") {
    return KnownSchema::LINKS_DRAFT6;

    // JSON Schema Draft4
  } else if (identifier == "http://json-schema.org/draft-04/schema#" ||
             identifier == "http://json-schema.org/draft-04/schema" ||
             identifier == "https://json-schema.org/draft-04/schema#" ||
             identifier == "https://json-schema.org/draft-04/schema") {
    return KnownSchema::JSONSCHEMA_DRAFT4;
  } else if (identifier == "http://json-schema.org/draft-04/hyper-schema#" ||
             identifier == "http://json-schema.org/draft-04/hyper-schema" ||
             identifier == "https://json-schema.org/draft-04/hyper-schema#" ||
             identifier == "https://json-schema.org/draft-04/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_DRAFT4;
  } else if (identifier == "http://json-schema.org/draft-04/links#" ||
             identifier == "http://json-schema.org/draft-04/links" ||
             identifier == "https://json-schema.org/draft-04/links#" ||
             identifier == "https://json-schema.org/draft-04/links") {
    return KnownSchema::LINKS_DRAFT4;

    // JSON Schema Draft3
  } else if (identifier == "http://json-schema.org/draft-03/schema#" ||
             identifier == "http://json-schema.org/draft-03/schema" ||
             identifier == "https://json-schema.org/draft-03/schema#" ||
             identifier == "https://json-schema.org/draft-03/schema") {
    return KnownSchema::JSONSCHEMA_DRAFT3;
  } else if (identifier == "http://json-schema.org/draft-03/hyper-schema#" ||
             identifier == "http://json-schema.org/draft-03/hyper-schema" ||
             identifier == "https://json-schema.org/draft-03/hyper-schema#" ||
             identifier == "https://json-schema.org/draft-03/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_DRAFT3;
  } else if (identifier == "http://json-schema.org/draft-03/links#" ||
             identifier == "http://json-schema.org/draft-03/links" ||
             identifier == "https://json-schema.org/draft-03/links#" ||
             identifier == "https://json-schema.org/draft-03/links") {
    return KnownSchema::LINKS_DRAFT3;
  } else if (identifier == "http://json-schema.org/draft-03/json-ref#" ||
             identifier == "http://json-schema.org/draft-03/json-ref" ||
             identifier == "https://json-schema.org/draft-03/json-ref#" ||
             identifier == "https://json-schema.org/draft-03/json-ref") {
    return KnownSchema::JSON_REF_DRAFT3;

    // JSON Schema Draft2
  } else if (identifier == "http://json-schema.org/draft-02/schema#" ||
             identifier == "http://json-schema.org/draft-02/schema" ||
             identifier == "https://json-schema.org/draft-02/schema#" ||
             identifier == "https://json-schema.org/draft-02/schema") {
    return KnownSchema::JSONSCHEMA_DRAFT2;
  } else if (identifier == "http://json-schema.org/draft-02/hyper-schema#" ||
             identifier == "http://json-schema.org/draft-02/hyper-schema" ||
             identifier == "https://json-schema.org/draft-02/hyper-schema#" ||
             identifier == "https://json-schema.org/draft-02/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_DRAFT2;
  } else if (identifier == "http://json-schema.org/draft-02/links#" ||
             identifier == "http://json-schema.org/draft-02/links" ||
             identifier == "https://json-schema.org/draft-02/links#" ||
             identifier == "https://json-schema.org/draft-02/links") {
    return KnownSchema::LINKS_DRAFT2;
  } else if (identifier == "http://json-schema.org/draft-02/json-ref#" ||
             identifier == "http://json-schema.org/draft-02/json-ref" ||
             identifier == "https://json-schema.org/draft-02/json-ref#" ||
             identifier == "https://json-schema.org/draft-02/json-ref") {
    return KnownSchema::JSON_REF_DRAFT2;

    // JSON Schema Draft1
  } else if (identifier == "http://json-schema.org/draft-01/schema#" ||
             identifier == "http://json-schema.org/draft-01/schema" ||
             identifier == "https://json-schema.org/draft-01/schema#" ||
             identifier == "https://json-schema.org/draft-01/schema") {
    return KnownSchema::JSONSCHEMA_DRAFT1;
  } else if (identifier == "http://json-schema.org/draft-01/hyper-schema#" ||
             identifier == "http://json-schema.org/draft-01/hyper-schema" ||
             identifier == "https://json-schema.org/draft-01/hyper-schema#" ||
             identifier == "https://json-schema.org/draft-01/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_DRAFT1;
  } else if (identifier == "http://json-schema.org/draft-01/links#" ||
             identifier == "http://json-schema.org/draft-01/links" ||
             identifier == "https://json-schema.org/draft-01/links#" ||
             identifier == "https://json-schema.org/draft-01/links") {
    return KnownSchema::LINKS_DRAFT1;
  } else if (identifier == "http://json-schema.org/draft-01/json-ref#" ||
             identifier == "http://json-schema.org/draft-01/json-ref" ||
             identifier == "https://json-schema.org/draft-01/json-ref#" ||
             identifier == "https://json-schema.org/draft-01/json-ref") {
    return KnownSchema::JSON_REF_DRAFT1;

    // JSON Schema Draft0
  } else if (identifier == "http://json-schema.org/draft-00/schema#" ||
             identifier == "http://json-schema.org/draft-00/schema" ||
             identifier == "https://json-schema.org/draft-00/schema#" ||
             identifier == "https://json-schema.org/draft-00/schema") {
    return KnownSchema::JSONSCHEMA_DRAFT0;
  } else if (identifier == "http://json-schema.org/draft-00/hyper-schema#" ||
             identifier == "http://json-schema.org/draft-00/hyper-schema" ||
             identifier == "https://json-schema.org/draft-00/hyper-schema#" ||
             identifier == "https://json-schema.org/draft-00/hyper-schema") {
    return KnownSchema::HYPERSCHEMA_DRAFT0;
  } else if (identifier == "http://json-schema.org/draft-00/links#" ||
             identifier == "http://json-schema.org/draft-00/links" ||
             identifier == "https://json-schema.org/draft-00/links#" ||
             identifier == "https://json-schema.org/draft-00/links") {
    return KnownSchema::LINKS_DRAFT0;
  } else if (identifier == "http://json-schema.org/draft-00/json-ref#" ||
             identifier == "http://json-schema.org/draft-00/json-ref" ||
             identifier == "https://json-schema.org/draft-00/json-ref#" ||
             identifier == "https://json-schema.org/draft-00/json-ref") {
    return KnownSchema::JSON_REF_DRAFT0;

    // OpenAPI v3.2
  } else if (identifier ==
             "https://spec.openapis.org/oas/3.2/dialect/2025-09-17") {
    return KnownSchema::OAS_3_2_DIALECT_2025_09_17;
  } else if (identifier ==
             "https://spec.openapis.org/oas/3.2/meta/2025-09-17") {
    return KnownSchema::OAS_3_2_META_2025_09_17;

    // OpenAPI v3.1
  } else if (identifier == "https://spec.openapis.org/oas/3.1/dialect/base") {
    return KnownSchema::OAS_3_1_DIALECT_BASE;
  } else if (identifier == "https://spec.openapis.org/oas/3.1/meta/base") {
    return KnownSchema::OAS_3_1_META_BASE;
  }

  return KnownSchema::UNKNOWN;
}

auto sourcemeta::blaze::schema_resolver(const std::string_view identifier)
    -> std::optional<sourcemeta::core::JSON> {
  switch (parse_identifier(identifier)) {
    case KnownSchema::JSONSCHEMA_2020_12:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/schema",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true,
        "https://json-schema.org/draft/2020-12/vocab/unevaluated": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true,
        "https://json-schema.org/draft/2020-12/vocab/meta-data": true,
        "https://json-schema.org/draft/2020-12/vocab/format-annotation": true,
        "https://json-schema.org/draft/2020-12/vocab/content": true
    },
    "$dynamicAnchor": "meta",

    "title": "Core and Validation specifications meta-schema",
    "allOf": [
        {"$ref": "meta/core"},
        {"$ref": "meta/applicator"},
        {"$ref": "meta/unevaluated"},
        {"$ref": "meta/validation"},
        {"$ref": "meta/meta-data"},
        {"$ref": "meta/format-annotation"},
        {"$ref": "meta/content"}
    ],
    "type": ["object", "boolean"],
    "$comment": "This meta-schema also defines keywords that have appeared in previous drafts in order to prevent incompatible extensions as they remain in common use.",
    "properties": {
        "definitions": {
            "$comment": "\"definitions\" has been replaced by \"$defs\".",
            "type": "object",
            "additionalProperties": { "$dynamicRef": "#meta" },
            "deprecated": true,
            "default": {}
        },
        "dependencies": {
            "$comment": "\"dependencies\" has been split and replaced by \"dependentSchemas\" and \"dependentRequired\" in order to serve their differing semantics.",
            "type": "object",
            "additionalProperties": {
                "anyOf": [
                    { "$dynamicRef": "#meta" },
                    { "$ref": "meta/validation#/$defs/stringArray" }
                ]
            },
            "deprecated": true,
            "default": {}
        },
        "$recursiveAnchor": {
            "$comment": "\"$recursiveAnchor\" has been replaced by \"$dynamicAnchor\".",
            "$ref": "meta/core#/$defs/anchorString",
            "deprecated": true
        },
        "$recursiveRef": {
            "$comment": "\"$recursiveRef\" has been replaced by \"$dynamicRef\".",
            "$ref": "meta/core#/$defs/uriReferenceString",
            "deprecated": true
        }
    }
}
)EOF");
    case KnownSchema::HYPERSCHEMA_2020_12:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/hyper-schema",
    "$id": "https://json-schema.org/draft/2020-12/hyper-schema",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true,
        "https://json-schema.org/draft/2020-12/vocab/unevaluated": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true,
        "https://json-schema.org/draft/2020-12/vocab/meta-data": true,
        "https://json-schema.org/draft/2020-12/vocab/format-annotation": true,
        "https://json-schema.org/draft/2020-12/vocab/content": true,
        "https://json-schema.org/draft/2019-09/vocab/hyper-schema": true
    },
    "$dynamicAnchor": "meta",

    "title": "JSON Hyper-Schema",
    "allOf": [
        { "$ref": "https://json-schema.org/draft/2020-12/schema" },
        { "$ref": "https://json-schema.org/draft/2020-12/meta/hyper-schema" }
    ],
    "links": [
        {
            "rel": "self",
            "href": "{+%24id}"
        }
    ]
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_APPLICATOR:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/applicator",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/applicator": true
    },
    "$dynamicAnchor": "meta",

    "title": "Applicator vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "prefixItems": { "$ref": "#/$defs/schemaArray" },
        "items": { "$dynamicRef": "#meta" },
        "contains": { "$dynamicRef": "#meta" },
        "additionalProperties": { "$dynamicRef": "#meta" },
        "properties": {
            "type": "object",
            "additionalProperties": { "$dynamicRef": "#meta" },
            "default": {}
        },
        "patternProperties": {
            "type": "object",
            "additionalProperties": { "$dynamicRef": "#meta" },
            "propertyNames": { "format": "regex" },
            "default": {}
        },
        "dependentSchemas": {
            "type": "object",
            "additionalProperties": { "$dynamicRef": "#meta" },
            "default": {}
        },
        "propertyNames": { "$dynamicRef": "#meta" },
        "if": { "$dynamicRef": "#meta" },
        "then": { "$dynamicRef": "#meta" },
        "else": { "$dynamicRef": "#meta" },
        "allOf": { "$ref": "#/$defs/schemaArray" },
        "anyOf": { "$ref": "#/$defs/schemaArray" },
        "oneOf": { "$ref": "#/$defs/schemaArray" },
        "not": { "$dynamicRef": "#meta" }
    },
    "$defs": {
        "schemaArray": {
            "type": "array",
            "minItems": 1,
            "items": { "$dynamicRef": "#meta" }
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_CONTENT:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/content",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/content": true
    },
    "$dynamicAnchor": "meta",

    "title": "Content vocabulary meta-schema",

    "type": ["object", "boolean"],
    "properties": {
        "contentEncoding": { "type": "string" },
        "contentMediaType": { "type": "string" },
        "contentSchema": { "$dynamicRef": "#meta" }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_CORE:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/core",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true
    },
    "$dynamicAnchor": "meta",

    "title": "Core vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "$id": {
            "$ref": "#/$defs/uriReferenceString",
            "$comment": "Non-empty fragments not allowed.",
            "pattern": "^[^#]*#?$"
        },
        "$schema": { "$ref": "#/$defs/uriString" },
        "$ref": { "$ref": "#/$defs/uriReferenceString" },
        "$anchor": { "$ref": "#/$defs/anchorString" },
        "$dynamicRef": { "$ref": "#/$defs/uriReferenceString" },
        "$dynamicAnchor": { "$ref": "#/$defs/anchorString" },
        "$vocabulary": {
            "type": "object",
            "propertyNames": { "$ref": "#/$defs/uriString" },
            "additionalProperties": {
                "type": "boolean"
            }
        },
        "$comment": {
            "type": "string"
        },
        "$defs": {
            "type": "object",
            "additionalProperties": { "$dynamicRef": "#meta" }
        }
    },
    "$defs": {
        "anchorString": {
            "type": "string",
            "pattern": "^[A-Za-z_][-A-Za-z0-9._]*$"
        },
        "uriString": {
            "type": "string",
            "format": "uri"
        },
        "uriReferenceString": {
            "type": "string",
            "format": "uri-reference"
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_FORMAT_ANNOTATION:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/format-annotation",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/format-annotation": true
    },
    "$dynamicAnchor": "meta",

    "title": "Format vocabulary meta-schema for annotation results",
    "type": ["object", "boolean"],
    "properties": {
        "format": { "type": "string" }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_FORMAT_ASSERTION:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/format-assertion",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/format-assertion": true
    },
    "$dynamicAnchor": "meta",

    "title": "Format vocabulary meta-schema for assertion results",
    "type": ["object", "boolean"],
    "properties": {
        "format": { "type": "string" }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_HYPER_SCHEMA:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/hyper-schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/hyper-schema",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/hyper-schema": true
    },
    "$dynamicAnchor": "meta",

    "title": "JSON Hyper-Schema Vocabulary Schema",
    "type": ["object", "boolean"],
    "properties": {
        "base": {
            "type": "string",
            "format": "uri-template"
        },
        "links": {
            "type": "array",
            "items": {
                "$ref": "https://json-schema.org/draft/2020-12/links"
            }
        }
    },
    "links": [
        {
            "rel": "self",
            "href": "{+%24id}"
        }
    ]
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_META_DATA:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/meta-data",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/meta-data": true
    },
    "$dynamicAnchor": "meta",

    "title": "Meta-data vocabulary meta-schema",

    "type": ["object", "boolean"],
    "properties": {
        "title": {
            "type": "string"
        },
        "description": {
            "type": "string"
        },
        "default": true,
        "deprecated": {
            "type": "boolean",
            "default": false
        },
        "readOnly": {
            "type": "boolean",
            "default": false
        },
        "writeOnly": {
            "type": "boolean",
            "default": false
        },
        "examples": {
            "type": "array",
            "items": true
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_UNEVALUATED:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/unevaluated",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/unevaluated": true
    },
    "$dynamicAnchor": "meta",

    "title": "Unevaluated applicator vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "unevaluatedItems": { "$dynamicRef": "#meta" },
        "unevaluatedProperties": { "$dynamicRef": "#meta" }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_VALIDATION:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/meta/validation",
    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/validation": true
    },
    "$dynamicAnchor": "meta",

    "title": "Validation vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "type": {
            "anyOf": [
                { "$ref": "#/$defs/simpleTypes" },
                {
                    "type": "array",
                    "items": { "$ref": "#/$defs/simpleTypes" },
                    "minItems": 1,
                    "uniqueItems": true
                }
            ]
        },
        "const": true,
        "enum": {
            "type": "array",
            "items": true
        },
        "multipleOf": {
            "type": "number",
            "exclusiveMinimum": 0
        },
        "maximum": {
            "type": "number"
        },
        "exclusiveMaximum": {
            "type": "number"
        },
        "minimum": {
            "type": "number"
        },
        "exclusiveMinimum": {
            "type": "number"
        },
        "maxLength": { "$ref": "#/$defs/nonNegativeInteger" },
        "minLength": { "$ref": "#/$defs/nonNegativeIntegerDefault0" },
        "pattern": {
            "type": "string",
            "format": "regex"
        },
        "maxItems": { "$ref": "#/$defs/nonNegativeInteger" },
        "minItems": { "$ref": "#/$defs/nonNegativeIntegerDefault0" },
        "uniqueItems": {
            "type": "boolean",
            "default": false
        },
        "maxContains": { "$ref": "#/$defs/nonNegativeInteger" },
        "minContains": {
            "$ref": "#/$defs/nonNegativeInteger",
            "default": 1
        },
        "maxProperties": { "$ref": "#/$defs/nonNegativeInteger" },
        "minProperties": { "$ref": "#/$defs/nonNegativeIntegerDefault0" },
        "required": { "$ref": "#/$defs/stringArray" },
        "dependentRequired": {
            "type": "object",
            "additionalProperties": {
                "$ref": "#/$defs/stringArray"
            }
        }
    },
    "$defs": {
        "nonNegativeInteger": {
            "type": "integer",
            "minimum": 0
        },
        "nonNegativeIntegerDefault0": {
            "$ref": "#/$defs/nonNegativeInteger",
            "default": 0
        },
        "simpleTypes": {
            "enum": [
                "array",
                "boolean",
                "integer",
                "null",
                "number",
                "object",
                "string"
            ]
        },
        "stringArray": {
            "type": "array",
            "items": { "type": "string" },
            "uniqueItems": true,
            "default": []
        }
    }
}
)EOF");
    case KnownSchema::LINKS_2020_12:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://json-schema.org/draft/2020-12/links",
    "title": "Link Description Object",

    "type": "object",
    "properties": {
        "anchor": {
            "type": "string",
            "format": "uri-template"
        },
        "anchorPointer": {
            "type": "string",
            "anyOf": [
                { "format": "json-pointer" },
                { "format": "relative-json-pointer" }
            ]
        },
        "rel": {
            "anyOf": [
                { "type": "string" },
                {
                    "type": "array",
                    "items": { "type": "string" },
                    "minItems": 1
                }
            ]
        },
        "href": {
            "type": "string",
            "format": "uri-template"
        },
        "hrefSchema": {
            "$dynamicRef": "https://json-schema.org/draft/2020-12/hyper-schema#meta",
            "default": false
        },
        "templatePointers": {
            "type": "object",
            "additionalProperties": {
                "type": "string",
                "anyOf": [
                    { "format": "json-pointer" },
                    { "format": "relative-json-pointer" }
                ]
            }
        },
        "templateRequired": {
            "type": "array",
            "items": {
                "type": "string"
            },
            "uniqueItems": true
        },
        "title": {
            "type": "string"
        },
        "description": {
            "type": "string"
        },
        "targetSchema": {
            "$dynamicRef": "https://json-schema.org/draft/2020-12/hyper-schema#meta",
            "default": true
        },
        "targetMediaType": {
            "type": "string"
        },
        "targetHints": {},
        "headerSchema": {
            "$dynamicRef": "https://json-schema.org/draft/2020-12/hyper-schema#meta",
            "default": true
        },
        "submissionMediaType": {
            "type": "string",
            "default": "application/json"
        },
        "submissionSchema": {
            "$dynamicRef": "https://json-schema.org/draft/2020-12/hyper-schema#meta",
            "default": true
        },
        "$comment": {
            "type": "string"
        }
    },
    "required": [ "rel", "href" ]
}
)EOF");
    case KnownSchema::JSONSCHEMA_2020_12_OUTPUT:
      return sourcemeta::core::parse_json(
          R"EOF({
  "$schema": "https://json-schema.org/draft/2020-12/schema",
  "$id": "https://json-schema.org/draft/2020-12/output/schema",
  "description": "A schema that validates the minimum requirements for validation output",

  "anyOf": [
    { "$ref": "#/$defs/flag" },
    { "$ref": "#/$defs/basic" },
    { "$ref": "#/$defs/detailed" },
    { "$ref": "#/$defs/verbose" }
  ],
  "$defs": {
    "outputUnit":{
      "properties": {
        "valid": { "type": "boolean" },
        "keywordLocation": {
          "type": "string",
          "format": "json-pointer"
        },
        "absoluteKeywordLocation": {
          "type": "string",
          "format": "uri"
        },
        "instanceLocation": {
          "type": "string",
          "format": "json-pointer"
        },
        "error": {
          "type": "string"
        },
        "errors": {
          "$ref": "#/$defs/outputUnitArray"
        },
        "annotations": {
          "$ref": "#/$defs/outputUnitArray"
        }
      },
      "required": [ "valid", "keywordLocation", "instanceLocation" ],
      "allOf": [
        {
          "if": {
            "properties": {
              "valid": { "const": false }
            }
          },
          "then": {
            "anyOf": [
              {
                "required": [ "error" ]
              },
              {
                "required": [ "errors" ]
              }
            ]
          }
        },
        {
          "if": {
            "anyOf": [
              {
                "properties": {
                  "keywordLocation": {
                    "pattern": "/\\$ref/"
                  }
                }
              },
              {
                "properties": {
                  "keywordLocation": {
                    "pattern": "/\\$dynamicRef/"
                  }
                }
              }
            ]
          },
          "then": {
            "required": [ "absoluteKeywordLocation" ]
          }
        }
      ]
    },
    "outputUnitArray": {
      "type": "array",
      "items": { "$ref": "#/$defs/outputUnit" }
    },
    "flag": {
      "properties": {
        "valid": { "type": "boolean" }
      },
      "required": [ "valid" ]
    },
    "basic": { "$ref": "#/$defs/outputUnit" },
    "detailed": { "$ref": "#/$defs/outputUnit" },
    "verbose": { "$ref": "#/$defs/outputUnit" }
  }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/schema",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/core": true,
        "https://json-schema.org/draft/2019-09/vocab/applicator": true,
        "https://json-schema.org/draft/2019-09/vocab/validation": true,
        "https://json-schema.org/draft/2019-09/vocab/meta-data": true,
        "https://json-schema.org/draft/2019-09/vocab/format": false,
        "https://json-schema.org/draft/2019-09/vocab/content": true
    },
    "$recursiveAnchor": true,

    "title": "Core and Validation specifications meta-schema",
    "allOf": [
        {"$ref": "meta/core"},
        {"$ref": "meta/applicator"},
        {"$ref": "meta/validation"},
        {"$ref": "meta/meta-data"},
        {"$ref": "meta/format"},
        {"$ref": "meta/content"}
    ],
    "type": ["object", "boolean"],
    "properties": {
        "definitions": {
            "$comment": "While no longer an official keyword as it is replaced by $defs, this keyword is retained in the meta-schema to prevent incompatible extensions as it remains in common use.",
            "type": "object",
            "additionalProperties": { "$recursiveRef": "#" },
            "default": {}
        },
        "dependencies": {
            "$comment": "\"dependencies\" is no longer a keyword, but schema authors should avoid redefining it to facilitate a smooth transition to \"dependentSchemas\" and \"dependentRequired\"",
            "type": "object",
            "additionalProperties": {
                "anyOf": [
                    { "$recursiveRef": "#" },
                    { "$ref": "meta/validation#/$defs/stringArray" }
                ]
            }
        }
    }
}
)EOF");
    case KnownSchema::HYPERSCHEMA_2019_09:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/hyper-schema",
    "$id": "https://json-schema.org/draft/2019-09/hyper-schema",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/core": true,
        "https://json-schema.org/draft/2019-09/vocab/applicator": true,
        "https://json-schema.org/draft/2019-09/vocab/validation": true,
        "https://json-schema.org/draft/2019-09/vocab/meta-data": true,
        "https://json-schema.org/draft/2019-09/vocab/format": false,
        "https://json-schema.org/draft/2019-09/vocab/content": true,
        "https://json-schema.org/draft/2019-09/vocab/hyper-schema": true
    },
    "$recursiveAnchor": true,

    "title": "JSON Hyper-Schema",
    "allOf": [
        {"$ref": "https://json-schema.org/draft/2019-09/schema"},
        {"$ref": "https://json-schema.org/draft/2019-09/meta/hyper-schema"}
    ],
    "links": [
        {
            "rel": "self",
            "href": "{+%24id}"
        }
    ]
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_APPLICATOR:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/meta/applicator",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/applicator": true
    },
    "$recursiveAnchor": true,

    "title": "Applicator vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "additionalItems": { "$recursiveRef": "#" },
        "unevaluatedItems": { "$recursiveRef": "#" },
        "items": {
            "anyOf": [
                { "$recursiveRef": "#" },
                { "$ref": "#/$defs/schemaArray" }
            ]
        },
        "contains": { "$recursiveRef": "#" },
        "additionalProperties": { "$recursiveRef": "#" },
        "unevaluatedProperties": { "$recursiveRef": "#" },
        "properties": {
            "type": "object",
            "additionalProperties": { "$recursiveRef": "#" },
            "default": {}
        },
        "patternProperties": {
            "type": "object",
            "additionalProperties": { "$recursiveRef": "#" },
            "propertyNames": { "format": "regex" },
            "default": {}
        },
        "dependentSchemas": {
            "type": "object",
            "additionalProperties": {
                "$recursiveRef": "#"
            }
        },
        "propertyNames": { "$recursiveRef": "#" },
        "if": { "$recursiveRef": "#" },
        "then": { "$recursiveRef": "#" },
        "else": { "$recursiveRef": "#" },
        "allOf": { "$ref": "#/$defs/schemaArray" },
        "anyOf": { "$ref": "#/$defs/schemaArray" },
        "oneOf": { "$ref": "#/$defs/schemaArray" },
        "not": { "$recursiveRef": "#" }
    },
    "$defs": {
        "schemaArray": {
            "type": "array",
            "minItems": 1,
            "items": { "$recursiveRef": "#" }
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_CONTENT:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/meta/content",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/content": true
    },
    "$recursiveAnchor": true,

    "title": "Content vocabulary meta-schema",

    "type": ["object", "boolean"],
    "properties": {
        "contentMediaType": { "type": "string" },
        "contentEncoding": { "type": "string" },
        "contentSchema": { "$recursiveRef": "#" }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_CORE:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/meta/core",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/core": true
    },
    "$recursiveAnchor": true,

    "title": "Core vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "$id": {
            "type": "string",
            "format": "uri-reference",
            "$comment": "Non-empty fragments not allowed.",
            "pattern": "^[^#]*#?$"
        },
        "$schema": {
            "type": "string",
            "format": "uri"
        },
        "$anchor": {
            "type": "string",
            "pattern": "^[A-Za-z][-A-Za-z0-9.:_]*$"
        },
        "$ref": {
            "type": "string",
            "format": "uri-reference"
        },
        "$recursiveRef": {
            "type": "string",
            "format": "uri-reference"
        },
        "$recursiveAnchor": {
            "type": "boolean",
            "default": false
        },
        "$vocabulary": {
            "type": "object",
            "propertyNames": {
                "type": "string",
                "format": "uri"
            },
            "additionalProperties": {
                "type": "boolean"
            }
        },
        "$comment": {
            "type": "string"
        },
        "$defs": {
            "type": "object",
            "additionalProperties": { "$recursiveRef": "#" },
            "default": {}
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_FORMAT:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/meta/format",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/format": true
    },
    "$recursiveAnchor": true,

    "title": "Format vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "format": { "type": "string" }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_HYPER_SCHEMA:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/hyper-schema",
    "$id": "https://json-schema.org/draft/2019-09/meta/hyper-schema",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/hyper-schema": true
    },
    "$recursiveAnchor": true,

    "title": "JSON Hyper-Schema Vocabulary Schema",
    "type": ["object", "boolean"],
    "properties": {
        "base": {
            "type": "string",
            "format": "uri-template"
        },
        "links": {
            "type": "array",
            "items": {
                "$ref": "https://json-schema.org/draft/2019-09/links"
            }
        }
    },
    "links": [
        {
            "rel": "self",
            "href": "{+%24id}"
        }
    ]
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_META_DATA:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/meta/meta-data",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/meta-data": true
    },
    "$recursiveAnchor": true,

    "title": "Meta-data vocabulary meta-schema",

    "type": ["object", "boolean"],
    "properties": {
        "title": {
            "type": "string"
        },
        "description": {
            "type": "string"
        },
        "default": true,
        "deprecated": {
            "type": "boolean",
            "default": false
        },
        "readOnly": {
            "type": "boolean",
            "default": false
        },
        "writeOnly": {
            "type": "boolean",
            "default": false
        },
        "examples": {
            "type": "array",
            "items": true
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_VALIDATION:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/meta/validation",
    "$vocabulary": {
        "https://json-schema.org/draft/2019-09/vocab/validation": true
    },
    "$recursiveAnchor": true,

    "title": "Validation vocabulary meta-schema",
    "type": ["object", "boolean"],
    "properties": {
        "multipleOf": {
            "type": "number",
            "exclusiveMinimum": 0
        },
        "maximum": {
            "type": "number"
        },
        "exclusiveMaximum": {
            "type": "number"
        },
        "minimum": {
            "type": "number"
        },
        "exclusiveMinimum": {
            "type": "number"
        },
        "maxLength": { "$ref": "#/$defs/nonNegativeInteger" },
        "minLength": { "$ref": "#/$defs/nonNegativeIntegerDefault0" },
        "pattern": {
            "type": "string",
            "format": "regex"
        },
        "maxItems": { "$ref": "#/$defs/nonNegativeInteger" },
        "minItems": { "$ref": "#/$defs/nonNegativeIntegerDefault0" },
        "uniqueItems": {
            "type": "boolean",
            "default": false
        },
        "maxContains": { "$ref": "#/$defs/nonNegativeInteger" },
        "minContains": {
            "$ref": "#/$defs/nonNegativeInteger",
            "default": 1
        },
        "maxProperties": { "$ref": "#/$defs/nonNegativeInteger" },
        "minProperties": { "$ref": "#/$defs/nonNegativeIntegerDefault0" },
        "required": { "$ref": "#/$defs/stringArray" },
        "dependentRequired": {
            "type": "object",
            "additionalProperties": {
                "$ref": "#/$defs/stringArray"
            }
        },
        "const": true,
        "enum": {
            "type": "array",
            "items": true
        },
        "type": {
            "anyOf": [
                { "$ref": "#/$defs/simpleTypes" },
                {
                    "type": "array",
                    "items": { "$ref": "#/$defs/simpleTypes" },
                    "minItems": 1,
                    "uniqueItems": true
                }
            ]
        }
    },
    "$defs": {
        "nonNegativeInteger": {
            "type": "integer",
            "minimum": 0
        },
        "nonNegativeIntegerDefault0": {
            "$ref": "#/$defs/nonNegativeInteger",
            "default": 0
        },
        "simpleTypes": {
            "enum": [
                "array",
                "boolean",
                "integer",
                "null",
                "number",
                "object",
                "string"
            ]
        },
        "stringArray": {
            "type": "array",
            "items": { "type": "string" },
            "uniqueItems": true,
            "default": []
        }
    }
}
)EOF");
    case KnownSchema::LINKS_2019_09:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/links",
    "title": "Link Description Object",
    "allOf": [
        { "required": [ "rel", "href" ] },
        { "$ref": "#/$defs/noRequiredFields" }
    ],
    "$defs": {
        "noRequiredFields": {
            "type": "object",
            "properties": {
                "anchor": {
                    "type": "string",
                    "format": "uri-template"
                },
                "anchorPointer": {
                    "type": "string",
                    "anyOf": [
                        { "format": "json-pointer" },
                        { "format": "relative-json-pointer" }
                    ]
                },
                "rel": {
                    "anyOf": [
                        { "type": "string" },
                        {
                            "type": "array",
                            "items": { "type": "string" },
                            "minItems": 1
                        }
                    ]
                },
                "href": {
                    "type": "string",
                    "format": "uri-template"
                },
                "hrefSchema": {
                    "$ref": "https://json-schema.org/draft/2019-09/hyper-schema",
                    "default": false
                },
                "templatePointers": {
                    "type": "object",
                    "additionalProperties": {
                        "type": "string",
                        "anyOf": [
                            { "format": "json-pointer" },
                            { "format": "relative-json-pointer" }
                        ]
                    }
                },
                "templateRequired": {
                    "type": "array",
                    "items": {
                        "type": "string"
                    },
                    "uniqueItems": true
                },
                "title": {
                    "type": "string"
                },
                "description": {
                    "type": "string"
                },
                "targetSchema": {
                    "$ref": "https://json-schema.org/draft/2019-09/hyper-schema",
                    "default": true
                },
                "targetMediaType": {
                    "type": "string"
                },
                "targetHints": { },
                "headerSchema": {
                    "$ref": "https://json-schema.org/draft/2019-09/hyper-schema",
                    "default": true
                },
                "submissionMediaType": {
                    "type": "string",
                    "default": "application/json"
                },
                "submissionSchema": {
                    "$ref": "https://json-schema.org/draft/2019-09/hyper-schema",
                    "default": true
                },
                "$comment": {
                    "type": "string"
                }
            }
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_2019_09_OUTPUT:
      return sourcemeta::core::parse_json(
          R"EOF({
  "$schema": "https://json-schema.org/draft/2019-09/schema",
  "$id": "https://json-schema.org/draft/2019-09/output/schema",
  "description": "A schema that validates the minimum requirements for validation output",

  "oneOf": [
    { "$ref": "#/$defs/flag" },
    { "$ref": "#/$defs/basic" },
    { "$ref": "#/$defs/detailed" },
    { "$ref": "#/$defs/verbose" }
  ],
  "$defs": {
    "outputUnit":{
      "properties": {
        "valid": { "type": "boolean" },
        "keywordLocation": {
          "type": "string",
          "format": "uri-reference"
        },
        "absoluteKeywordLocation": {
          "type": "string",
          "format": "uri"
        },
        "instanceLocation": {
          "type": "string",
          "format": "uri-reference"
        },
        "errors": {
          "$ref": "#/$defs/outputUnitArray"
        },
        "annotations": {
          "$ref": "#/$defs/outputUnitArray"
        }
      },
      "required": [ "valid", "keywordLocation", "instanceLocation" ],
      "allOf": [
        {
          "if": {
            "properties": {
              "valid": { "const": false }
            }
          },
          "then": {
            "required": [ "errors" ]
          }
        },
        {
          "if": {
            "anyOf": [
              {
                "properties": {
                  "keywordLocation": {
                    "pattern": "/\\$ref/"
                  }
                }
              },
              {
                "properties": {
                  "keywordLocation": {
                    "pattern": "/\\$recursiveRef/"
                  }
                }
              }
            ]
          },
          "then": {
            "required": [ "absoluteKeywordLocation" ]
          }
        }
      ]
    },
    "outputUnitArray": {
      "type": "array",
      "items": { "$ref": "#/$defs/outputUnit" }
    },
    "flag": {
      "properties": {
        "valid": { "type": "boolean" }
      },
      "required": [ "valid" ]
    },
    "basic": { "$ref": "#/$defs/outputUnit" },
    "detailed": { "$ref": "#/$defs/outputUnit" },
    "verbose": { "$ref": "#/$defs/outputUnit" }
  }
}
)EOF");
    case KnownSchema::HYPERSCHEMA_2019_09_OUTPUT:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://json-schema.org/draft/2019-09/output/hyper-schema",
    "title": "JSON Hyper-Schema Output",
    "type": "array",
    "items": {
        "allOf": [
            {"$ref": "https://json-schema.org/draft/2019-09/links#/$defs/noRequiredFields" }
        ],
        "type": "object",
        "required": [
            "contextUri",
            "contextPointer",
            "rel",
            "attachmentPointer"
        ],
        "if": { "required": [ "hrefSchema" ] },
        "then": { "required": [ "hrefInputTemplates", "hrefPrepopulatedInput" ] },
        "else": { "required": [ "targetUri" ] },
        "properties": {
            "contextUri": {
                "$comment": "The fully resolved URI of the link context, including a fragment if it is possible to construct one for the given media type and instance",
                "type": "string",
                "format": "uri"
            },
            "contextPointer": {
                "$comment": "The absolute JSON Pointer to the location in the instance that is the context of the link.  If the context resource supports JSON Pointer fragments, this will the string form of the identical JSON Pointer",
                "type": "string",
                "format": "json-pointer"
            },
            "rel": {
                "type": "string"
            },
            "targetUri": {
                "$comment": "The fully resolved target URI",
                "type": "string",
                "format": "uri"
            },
            "hrefInputTemplates": {
                "$comment": "The list of partially resolved URI Templates, starting with \"href\", followed by applicable \"base\" values from nearest to furthest.",
                "type": "array",
                "items": {
                    "type": "string",
                    "format": "uri-template"
                }
            },
            "hrefPrepopulatedInput": {
                "$comment": "The initial data set to be presented with the input form when URI Template input is accepted.",
                "type": "object",
                "propertyNames": {
                    "$comment": "These are all URI Template variable names, specifically the 'varname' production from RFC 6570, Section 2.3",
                    "pattern": "^(?:\\w|(?:%[a-f\\d]{2}))+(?:\\.(?:\\w|(?:%[a-f\\d]{2})))*$"
                }
            },
            "attachmentPointer": {
                "$comment": "The absolute JSON Pointer, in string form, of the position to which this resolved link applies",
                "type": "string",
                "format": "json-pointer"
            }
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_DRAFT7:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "http://json-schema.org/draft-07/schema#",
    "$id": "http://json-schema.org/draft-07/schema#",
    "title": "Core schema meta-schema",
    "definitions": {
        "schemaArray": {
            "type": "array",
            "minItems": 1,
            "items": { "$ref": "#" }
        },
        "nonNegativeInteger": {
            "type": "integer",
            "minimum": 0
        },
        "nonNegativeIntegerDefault0": {
            "allOf": [
                { "$ref": "#/definitions/nonNegativeInteger" },
                { "default": 0 }
            ]
        },
        "simpleTypes": {
            "enum": [
                "array",
                "boolean",
                "integer",
                "null",
                "number",
                "object",
                "string"
            ]
        },
        "stringArray": {
            "type": "array",
            "items": { "type": "string" },
            "uniqueItems": true,
            "default": []
        }
    },
    "type": ["object", "boolean"],
    "properties": {
        "$id": {
            "type": "string",
            "format": "uri-reference"
        },
        "$schema": {
            "type": "string",
            "format": "uri"
        },
        "$ref": {
            "type": "string",
            "format": "uri-reference"
        },
        "$comment": {
            "type": "string"
        },
        "title": {
            "type": "string"
        },
        "description": {
            "type": "string"
        },
        "default": true,
        "readOnly": {
            "type": "boolean",
            "default": false
        },
        "writeOnly": {
            "type": "boolean",
            "default": false
        },
        "examples": {
            "type": "array",
            "items": true
        },
        "multipleOf": {
            "type": "number",
            "exclusiveMinimum": 0
        },
        "maximum": {
            "type": "number"
        },
        "exclusiveMaximum": {
            "type": "number"
        },
        "minimum": {
            "type": "number"
        },
        "exclusiveMinimum": {
            "type": "number"
        },
        "maxLength": { "$ref": "#/definitions/nonNegativeInteger" },
        "minLength": { "$ref": "#/definitions/nonNegativeIntegerDefault0" },
        "pattern": {
            "type": "string",
            "format": "regex"
        },
        "additionalItems": { "$ref": "#" },
        "items": {
            "anyOf": [
                { "$ref": "#" },
                { "$ref": "#/definitions/schemaArray" }
            ],
            "default": true
        },
        "maxItems": { "$ref": "#/definitions/nonNegativeInteger" },
        "minItems": { "$ref": "#/definitions/nonNegativeIntegerDefault0" },
        "uniqueItems": {
            "type": "boolean",
            "default": false
        },
        "contains": { "$ref": "#" },
        "maxProperties": { "$ref": "#/definitions/nonNegativeInteger" },
        "minProperties": { "$ref": "#/definitions/nonNegativeIntegerDefault0" },
        "required": { "$ref": "#/definitions/stringArray" },
        "additionalProperties": { "$ref": "#" },
        "definitions": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "default": {}
        },
        "properties": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "default": {}
        },
        "patternProperties": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "propertyNames": { "format": "regex" },
            "default": {}
        },
        "dependencies": {
            "type": "object",
            "additionalProperties": {
                "anyOf": [
                    { "$ref": "#" },
                    { "$ref": "#/definitions/stringArray" }
                ]
            }
        },
        "propertyNames": { "$ref": "#" },
        "const": true,
        "enum": {
            "type": "array",
            "items": true,
            "minItems": 1,
            "uniqueItems": true
        },
        "type": {
            "anyOf": [
                { "$ref": "#/definitions/simpleTypes" },
                {
                    "type": "array",
                    "items": { "$ref": "#/definitions/simpleTypes" },
                    "minItems": 1,
                    "uniqueItems": true
                }
            ]
        },
        "format": { "type": "string" },
        "contentMediaType": { "type": "string" },
        "contentEncoding": { "type": "string" },
        "if": { "$ref": "#" },
        "then": { "$ref": "#" },
        "else": { "$ref": "#" },
        "allOf": { "$ref": "#/definitions/schemaArray" },
        "anyOf": { "$ref": "#/definitions/schemaArray" },
        "oneOf": { "$ref": "#/definitions/schemaArray" },
        "not": { "$ref": "#" }
    },
    "default": true
}
)EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT7:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "http://json-schema.org/draft-07/hyper-schema#",
    "$id": "http://json-schema.org/draft-07/hyper-schema#",
    "title": "JSON Hyper-Schema",
    "definitions": {
        "schemaArray": {
            "allOf": [
                { "$ref": "http://json-schema.org/draft-07/schema#/definitions/schemaArray" },
                {
                    "items": { "$ref": "#" }
                }
            ]
        }
    },
    "allOf": [ { "$ref": "http://json-schema.org/draft-07/schema#" } ],
    "properties": {
        "additionalItems": { "$ref": "#" },
        "additionalProperties": { "$ref": "#"},
        "dependencies": {
            "additionalProperties": {
                "anyOf": [
                    { "$ref": "#" },
                    { "type": "array" }
                ]
            }
        },
        "items": {
            "anyOf": [
                { "$ref": "#" },
                { "$ref": "#/definitions/schemaArray" }
            ]
        },
        "definitions": {
            "additionalProperties": { "$ref": "#" }
        },
        "patternProperties": {
            "additionalProperties": { "$ref": "#" }
        },
        "properties": {
            "additionalProperties": { "$ref": "#" }
        },
        "if": { "$ref": "#" },
        "then": { "$ref": "#" },
        "else": { "$ref": "#" },
        "allOf": { "$ref": "#/definitions/schemaArray" },
        "anyOf": { "$ref": "#/definitions/schemaArray" },
        "oneOf": { "$ref": "#/definitions/schemaArray" },
        "not": { "$ref": "#" },
        "contains": { "$ref": "#" },
        "propertyNames": { "$ref": "#" },
        "base": {
            "type": "string",
            "format": "uri-template"
        },
        "links": {
            "type": "array",
            "items": {
                "$ref": "http://json-schema.org/draft-07/links#"
            }
        }
    },
    "links": [
        {
            "rel": "self",
            "href": "{+%24id}"
        }
    ]
}
)EOF");
    case KnownSchema::LINKS_DRAFT7:
      return sourcemeta::core::parse_json(R"EOF({
    "$schema": "http://json-schema.org/draft-07/hyper-schema#",
    "$id": "http://json-schema.org/draft-07/links#",
    "title": "Link Description Object",
    "allOf": [
        { "required": [ "rel", "href" ] },
        { "$ref": "#/definitions/noRequiredFields" }
    ],
    "definitions": {
        "noRequiredFields": {
            "type": "object",
            "properties": {
                "anchor": {
                    "type": "string",
                    "format": "uri-template"
                },
                "anchorPointer": {
                    "type": "string",
                    "anyOf": [
                        { "format": "json-pointer" },
                        { "format": "relative-json-pointer" }
                    ]
                },
                "rel": {
                    "type": "string"
                },
                "href": {
                    "type": "string",
                    "format": "uri-template"
                },
                "hrefSchema": {
                    "$ref": "http://json-schema.org/draft-07/hyper-schema#"
                },
                "templatePointers": {
                    "type": "object",
                    "additionalProperties": {
                        "type": "string",
                        "anyOf": [
                            { "format": "json-pointer" },
                            { "format": "relative-json-pointer" }
                        ]
                    }
                },
                "templateRequired": {
                    "type": "array",
                    "items": {
                        "type": "string"
                    },
                    "uniqueItems": true
                },
                "title": {
                    "type": "string"
                },
                "description": {
                    "type": "string"
                },
                "targetSchema": {
                    "$ref": "http://json-schema.org/draft-07/hyper-schema#"
                },
                "targetMediaType": {
                    "type": "string"
                },
                "targetHints": { },
                "headerSchema": {
                    "$ref": "http://json-schema.org/draft-07/hyper-schema#"
                },
                "submissionMediaType": {
                    "type": "string",
                    "default": "application/json"
                },
                "submissionSchema": {
                    "$ref": "http://json-schema.org/draft-07/hyper-schema#"
                },
                "$comment": {
                    "type": "string"
                }
            }
        }
    }
}
)EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT7_OUTPUT:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$id": "http://json-schema.org/draft-07/hyper-schema-output",
    "$schema": "http://json-schema.org/draft-07/schema#",
    "type": "array",
    "items": {
        "allOf": [
            {"$ref": "http://json-schema.org/draft-07/links#/definitions/noRequiredFields" }
        ],
        "type": "object",
        "required": [
            "contextUri",
            "contextPointer",
            "rel",
            "attachmentPointer"
        ],
        "if": { "required": [ "hrefSchema" ] },
        "then": { "required": [ "hrefInputTemplates", "hrefPrepopulatedInput" ] },
        "else": { "required": [ "targetUri" ] },
        "properties": {
            "contextUri": {
                "$comment": "The fully resolved URI of the link context, including a fragment if it is possible to construct one for the given media type and instance",
                "type": "string",
                "format": "uri"
            },
            "contextPointer": {
                "$comment": "The absolute JSON Pointer to the location in the instance that is the context of the link.  If the context resource supports JSON Pointer fragments, this will the string form of the identical JSON Pointer",
                "type": "string",
                "format": "json-pointer"
            },
            "rel": {
                "type": "string"
            },
            "targetUri": {
                "$comment": "The fully resolved target URI",
                "type": "string",
                "format": "uri"
            },
            "hrefInputTemplates": {
                "$comment": "The list of partially resolved URI Templates, starting with \"href\", followed by applicable \"base\" values from nearest to furthest.",
                "type": "array",
                "items": {
                    "type": "string",
                    "format": "uri-template"
                }
            },
            "hrefPrepopulatedInput": {
                "$comment": "The initial data set to be presented with the input form when URI Tempalte input is accepted.",
                "type": "object",
                "propertyNames": {
                    "$comment": "These are all URI Template variable names, specifically the 'varname' production from RFC 6570, Section 2.3",
                    "pattern": "^(?:\\w|(?:%[a-f\\d]{2}))+(?:\\.(?:\\w|(?:%[a-f\\d]{2})))*$"
                }
            },
            "attachmentPointer": {
                "$comment": "The absolute JSON Pointer, in string form, of the position to which this resolved link applies",
                "type": "string",
                "format": "json-pointer"
            }
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_DRAFT6:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "http://json-schema.org/draft-06/schema#",
    "$id": "http://json-schema.org/draft-06/schema#",
    "title": "Core schema meta-schema",
    "definitions": {
        "schemaArray": {
            "type": "array",
            "minItems": 1,
            "items": { "$ref": "#" }
        },
        "nonNegativeInteger": {
            "type": "integer",
            "minimum": 0
        },
        "nonNegativeIntegerDefault0": {
            "allOf": [
                { "$ref": "#/definitions/nonNegativeInteger" },
                { "default": 0 }
            ]
        },
        "simpleTypes": {
            "enum": [
                "array",
                "boolean",
                "integer",
                "null",
                "number",
                "object",
                "string"
            ]
        },
        "stringArray": {
            "type": "array",
            "items": { "type": "string" },
            "uniqueItems": true,
            "default": []
        }
    },
    "type": ["object", "boolean"],
    "properties": {
        "$id": {
            "type": "string",
            "format": "uri-reference"
        },
        "$schema": {
            "type": "string",
            "format": "uri"
        },
        "$ref": {
            "type": "string",
            "format": "uri-reference"
        },
        "title": {
            "type": "string"
        },
        "description": {
            "type": "string"
        },
        "default": {},
        "examples": {
            "type": "array",
            "items": {}
        },
        "multipleOf": {
            "type": "number",
            "exclusiveMinimum": 0
        },
        "maximum": {
            "type": "number"
        },
        "exclusiveMaximum": {
            "type": "number"
        },
        "minimum": {
            "type": "number"
        },
        "exclusiveMinimum": {
            "type": "number"
        },
        "maxLength": { "$ref": "#/definitions/nonNegativeInteger" },
        "minLength": { "$ref": "#/definitions/nonNegativeIntegerDefault0" },
        "pattern": {
            "type": "string",
            "format": "regex"
        },
        "additionalItems": { "$ref": "#" },
        "items": {
            "anyOf": [
                { "$ref": "#" },
                { "$ref": "#/definitions/schemaArray" }
            ],
            "default": {}
        },
        "maxItems": { "$ref": "#/definitions/nonNegativeInteger" },
        "minItems": { "$ref": "#/definitions/nonNegativeIntegerDefault0" },
        "uniqueItems": {
            "type": "boolean",
            "default": false
        },
        "contains": { "$ref": "#" },
        "maxProperties": { "$ref": "#/definitions/nonNegativeInteger" },
        "minProperties": { "$ref": "#/definitions/nonNegativeIntegerDefault0" },
        "required": { "$ref": "#/definitions/stringArray" },
        "additionalProperties": { "$ref": "#" },
        "definitions": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "default": {}
        },
        "properties": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "default": {}
        },
        "patternProperties": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "propertyNames": { "format": "regex" },
            "default": {}
        },
        "dependencies": {
            "type": "object",
            "additionalProperties": {
                "anyOf": [
                    { "$ref": "#" },
                    { "$ref": "#/definitions/stringArray" }
                ]
            }
        },
        "propertyNames": { "$ref": "#" },
        "const": {},
        "enum": {
            "type": "array",
            "minItems": 1,
            "uniqueItems": true
        },
        "type": {
            "anyOf": [
                { "$ref": "#/definitions/simpleTypes" },
                {
                    "type": "array",
                    "items": { "$ref": "#/definitions/simpleTypes" },
                    "minItems": 1,
                    "uniqueItems": true
                }
            ]
        },
        "format": { "type": "string" },
        "allOf": { "$ref": "#/definitions/schemaArray" },
        "anyOf": { "$ref": "#/definitions/schemaArray" },
        "oneOf": { "$ref": "#/definitions/schemaArray" },
        "not": { "$ref": "#" }
    },
    "default": {}
}
)EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT6:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "http://json-schema.org/draft-06/hyper-schema#",
    "$id": "http://json-schema.org/draft-06/hyper-schema#",
    "title": "JSON Hyper-Schema",
    "definitions": {
        "schemaArray": {
            "allOf": [
                { "$ref": "http://json-schema.org/draft-06/schema#/definitions/schemaArray" },
                {
                    "items": { "$ref": "#" }
                }
            ]
        },
        "linkDescription": {
            "title": "Link Description Object",
            "type": "object",
            "required": [ "href" ],
            "properties": {
                "href": {
                    "description": "a URI template, as defined by RFC 6570",
                    "type": "string",
                    "format": "uri-template"
                },
                "hrefSchema": {
                    "description": "a schema for validating user input to the URI template, where the input is in the form of a JSON object with property names matching variable names in \"href\"",
                    "allOf": [ {"$ref": "#"} ]
                },
                "rel": {
                    "description": "relation to the target resource of the link",
                    "type": "string"
                },
                "title": {
                    "description": "a title for the link",
                    "type": "string"
                },
                "targetSchema": {
                    "description": "JSON Schema describing the link target",
                    "allOf": [ { "$ref": "#" } ]
                },
                "mediaType": {
                    "description": "media type (as defined by RFC 2046) describing the link target",
                    "type": "string"
                },
                "submissionEncType": {
                    "description": "The media type in which to submit data along with the request",
                    "type": "string",
                    "default": "application/json"
                },
                "submissionSchema": {
                    "description": "Schema describing the data to submit along with the request",
                    "allOf": [ { "$ref": "#" } ]
                }
            }
        }
    },
    "allOf": [ { "$ref": "http://json-schema.org/draft-06/schema#" } ],
    "properties": {
        "additionalItems": {
            "anyOf": [
                { "type": "boolean" },
                { "$ref": "#" }
            ]
        },
        "additionalProperties": {
            "anyOf": [
                { "type": "boolean" },
                { "$ref": "#" }
            ]
        },
        "dependencies": {
            "additionalProperties": {
                "anyOf": [
                    { "$ref": "#" },
                    { "type": "array" }
                ]
            }
        },
        "items": {
            "anyOf": [
                { "$ref": "#" },
                { "$ref": "#/definitions/schemaArray" }
            ]
        },
        "definitions": {
            "additionalProperties": { "$ref": "#" }
        },
        "patternProperties": {
            "additionalProperties": { "$ref": "#" }
        },
        "properties": {
            "additionalProperties": { "$ref": "#" }
        },
        "allOf": { "$ref": "#/definitions/schemaArray" },
        "anyOf": { "$ref": "#/definitions/schemaArray" },
        "oneOf": { "$ref": "#/definitions/schemaArray" },
        "not": { "$ref": "#" },

        "contains": { "$ref": "#" },
        "propertyNames": { "$ref": "#" },
        "base": {
            "description": "URI Template resolved as for the 'href' keyword in the Link Description Object.  The resulting URI Reference is resolved against the current URI base and sets the new URI base for URI references within the instance.",
            "type": "string"
        },
        "links": {
            "type": "array",
            "items": { "$ref": "#/definitions/linkDescription" }
        },
        "media": {
            "type": "object",
            "properties": {
                "type": {
                    "description": "A media type, as described in RFC 2046",
                    "type": "string"
                },
                "binaryEncoding": {
                    "description": "A content encoding scheme, as described in RFC 2045",
                    "type": "string"
                }
            }
        },
        "readOnly": {
            "description": "If true, indicates that the value of this property is controlled by the server.",
            "type": "boolean",
            "default": false
        }
    },
    "links": [
        {
            "rel": "self",
            "href": "{+%24id}"
        }
    ]
}
)EOF");
    case KnownSchema::LINKS_DRAFT6:
      return sourcemeta::core::parse_json(R"EOF({
    "$schema": "http://json-schema.org/draft-06/hyper-schema#",
    "$id": "http://json-schema.org/draft-06/links#",
    "title": "Link Description Object",
    "type": "object",
    "required": [ "href" ],
    "properties": {
        "href": {
            "description": "a URI template, as defined by RFC 6570",
            "type": "string",
            "format": "uri-template"
        },
        "hrefSchema": {
            "description": "a schema for validating user input to the URI template, where the input is in the form of a JSON object with property names matching variable names in \"href\"",
            "allOf": [ {"$ref": "#"} ]
        },
        "rel": {
            "description": "relation to the target resource of the link",
            "type": "string"
        },
        "title": {
            "description": "a title for the link",
            "type": "string"
        },
        "targetSchema": {
            "description": "JSON Schema describing the link target",
            "allOf": [ { "$ref": "hyper-schema#" } ]
        },
        "mediaType": {
            "description": "media type (as defined by RFC 2046) describing the link target",
            "type": "string"
        },
        "submissionEncType": {
            "description": "The media type in which to submit data along with the request",
            "type": "string",
            "default": "application/json"
        },
        "submissionSchema": {
            "description": "Schema describing the data to submit along with the request",
            "allOf": [ { "$ref": "hyper-schema#" } ]
        }
    }
}
)EOF");
    case KnownSchema::JSONSCHEMA_DRAFT4:
      return sourcemeta::core::parse_json(
          R"EOF({
    "id": "http://json-schema.org/draft-04/schema#",
    "$schema": "http://json-schema.org/draft-04/schema#",
    "description": "Core schema meta-schema",
    "definitions": {
        "schemaArray": {
            "type": "array",
            "minItems": 1,
            "items": { "$ref": "#" }
        },
        "positiveInteger": {
            "type": "integer",
            "minimum": 0
        },
        "positiveIntegerDefault0": {
            "allOf": [ { "$ref": "#/definitions/positiveInteger" }, { "default": 0 } ]
        },
        "simpleTypes": {
            "enum": [ "array", "boolean", "integer", "null", "number", "object", "string" ]
        },
        "stringArray": {
            "type": "array",
            "items": { "type": "string" },
            "minItems": 1,
            "uniqueItems": true
        }
    },
    "type": "object",
    "properties": {
        "id": {
            "type": "string"
        },
        "$schema": {
            "type": "string"
        },
        "title": {
            "type": "string"
        },
        "description": {
            "type": "string"
        },
        "default": {},
        "multipleOf": {
            "type": "number",
            "minimum": 0,
            "exclusiveMinimum": true
        },
        "maximum": {
            "type": "number"
        },
        "exclusiveMaximum": {
            "type": "boolean",
            "default": false
        },
        "minimum": {
            "type": "number"
        },
        "exclusiveMinimum": {
            "type": "boolean",
            "default": false
        },
        "maxLength": { "$ref": "#/definitions/positiveInteger" },
        "minLength": { "$ref": "#/definitions/positiveIntegerDefault0" },
        "pattern": {
            "type": "string",
            "format": "regex"
        },
        "additionalItems": {
            "anyOf": [
                { "type": "boolean" },
                { "$ref": "#" }
            ],
            "default": {}
        },
        "items": {
            "anyOf": [
                { "$ref": "#" },
                { "$ref": "#/definitions/schemaArray" }
            ],
            "default": {}
        },
        "maxItems": { "$ref": "#/definitions/positiveInteger" },
        "minItems": { "$ref": "#/definitions/positiveIntegerDefault0" },
        "uniqueItems": {
            "type": "boolean",
            "default": false
        },
        "maxProperties": { "$ref": "#/definitions/positiveInteger" },
        "minProperties": { "$ref": "#/definitions/positiveIntegerDefault0" },
        "required": { "$ref": "#/definitions/stringArray" },
        "additionalProperties": {
            "anyOf": [
                { "type": "boolean" },
                { "$ref": "#" }
            ],
            "default": {}
        },
        "definitions": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "default": {}
        },
        "properties": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "default": {}
        },
        "patternProperties": {
            "type": "object",
            "additionalProperties": { "$ref": "#" },
            "default": {}
        },
        "dependencies": {
            "type": "object",
            "additionalProperties": {
                "anyOf": [
                    { "$ref": "#" },
                    { "$ref": "#/definitions/stringArray" }
                ]
            }
        },
        "enum": {
            "type": "array",
            "minItems": 1,
            "uniqueItems": true
        },
        "type": {
            "anyOf": [
                { "$ref": "#/definitions/simpleTypes" },
                {
                    "type": "array",
                    "items": { "$ref": "#/definitions/simpleTypes" },
                    "minItems": 1,
                    "uniqueItems": true
                }
            ]
        },
        "format": { "type": "string" },
        "allOf": { "$ref": "#/definitions/schemaArray" },
        "anyOf": { "$ref": "#/definitions/schemaArray" },
        "oneOf": { "$ref": "#/definitions/schemaArray" },
        "not": { "$ref": "#" }
    },
    "dependencies": {
        "exclusiveMaximum": [ "maximum" ],
        "exclusiveMinimum": [ "minimum" ]
    },
    "default": {}
}
)EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT4:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$schema": "http://json-schema.org/draft-04/hyper-schema#",
    "id": "http://json-schema.org/draft-04/hyper-schema#",
    "title": "JSON Hyper-Schema",
    "allOf": [
        {"$ref": "http://json-schema.org/draft-04/schema#"}
    ],
    "properties": {
        "additionalItems": {
            "anyOf": [
                {"type": "boolean"},
                {"$ref": "#"}
            ]
        },
        "additionalProperties": {
            "anyOf": [
                {"type": "boolean"},
                {"$ref": "#"}
            ]
        },
        "dependencies": {
            "additionalProperties": {
                "anyOf": [
                    {"$ref": "#"},
                    {"type": "array"}
                ]
            }
        },
        "items": {
            "anyOf": [
                {"$ref": "#"},
                {"$ref": "#/definitions/schemaArray"}
            ]
        },
        "definitions": {
            "additionalProperties": {"$ref": "#"}
        },
        "patternProperties": {
            "additionalProperties": {"$ref": "#"}
        },
        "properties": {
            "additionalProperties": {"$ref": "#"}
        },
        "allOf": {"$ref": "#/definitions/schemaArray"},
        "anyOf": {"$ref": "#/definitions/schemaArray"},
        "oneOf": {"$ref": "#/definitions/schemaArray"},
        "not": { "$ref": "#" },

        "links": {
            "type": "array",
            "items": {"$ref": "#/definitions/linkDescription"}
        },
        "fragmentResolution": {
            "type": "string"
        },
        "media": {
            "type": "object",
            "properties": {
                "type": {
                    "description": "A media type, as described in RFC 2046",
                    "type": "string"
                },
                "binaryEncoding": {
                    "description": "A content encoding scheme, as described in RFC 2045",
                    "type": "string"
                }
            }
        },
        "pathStart": {
            "description": "Instances' URIs must start with this value for this schema to apply to them",
            "type": "string",
            "format": "uri"
        }
    },
    "definitions": {
        "schemaArray": {
            "type": "array",
            "items": {"$ref": "#"}
        },
        "linkDescription": {
            "title": "Link Description Object",
            "type": "object",
            "required": ["href", "rel"],
            "properties": {
                "href": {
                    "description": "a URI template, as defined by RFC 6570, with the addition of the $, ( and ) characters for pre-processing",
                    "type": "string"
                },
                "rel": {
                    "description": "relation to the target resource of the link",
                    "type": "string"
                },
                "title": {
                    "description": "a title for the link",
                    "type": "string"
                },
                "targetSchema": {
                    "description": "JSON Schema describing the link target",
                    "$ref": "#"
                },
                "mediaType": {
                    "description": "media type (as defined by RFC 2046) describing the link target",
                    "type": "string"
                },
                "method": {
                    "description": "method for requesting the target of the link (e.g. for HTTP this might be \"GET\" or \"DELETE\")",
                    "type": "string"
                },
                "encType": {
                    "description": "The media type in which to submit data along with the request",
                    "type": "string",
                    "default": "application/json"
                },
                "schema": {
                    "description": "Schema describing the data to submit along with the request",
                    "$ref": "#"
                }
            }
        },
        "readOnly": {
            "description": "If true, indicates that the value of this property is controlled by the server.",
            "type": "boolean",
            "default": false
        }
    },
    "links": [
        {
            "rel": "self",
            "href": "{+id}"
        },
        {
            "rel": "full",
            "href": "{+($ref)}"
        }
    ]
}
)EOF");
    case KnownSchema::LINKS_DRAFT4:
      return sourcemeta::core::parse_json(R"EOF({
	"$schema" : "http://json-schema.org/draft-04/hyper-schema#",
	"id" : "http://json-schema.org/draft-04/links#",
	"type" : "object",
	
	"properties" : {
		"rel" : {
			"type" : "string"
		},

		"href" : {
			"type" : "string"
		},

		"template" : {
			"type" : "string"
		},
		
		"targetSchema" : {"$ref" : "http://json-schema.org/draft-04/hyper-schema#"},
		
		"method" : {
			"type" : "string",
			"default" : "GET"
		},
		
		"enctype" : {
			"type" : "string"
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "http://json-schema.org/draft-04/hyper-schema#"}
		}
	},
	
	"required" : ["rel", "href"],
	
	"dependencies" : {
		"enctype" : ["method"]
	}
}
)EOF");
    case KnownSchema::JSONSCHEMA_DRAFT3:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-03/schema#",
	"id" : "http://json-schema.org/draft-03/schema#",
	"type" : "object",
	
	"properties" : {
		"type" : {
			"type" : ["string", "array"],
			"items" : {
				"type" : ["string", {"$ref" : "#"}]
			},
			"uniqueItems" : true,
			"default" : "any"
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "#"},
			"default" : {}
		},
		
		"patternProperties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "#"},
			"default" : {}
		},
		
		"additionalProperties" : {
			"type" : [{"$ref" : "#"}, "boolean"],
			"default" : {}
		},
		
		"items" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"default" : {}
		},
		
		"additionalItems" : {
			"type" : [{"$ref" : "#"}, "boolean"],
			"default" : {}
		},
		
		"required" : {
			"type" : "boolean",
			"default" : false
		},
		
		"dependencies" : {
			"type" : "object",
			"additionalProperties" : {
				"type" : ["string", "array", {"$ref" : "#"}],
				"items" : {
					"type" : "string"
				}
			},
			"default" : {}
		},
		
		"minimum" : {
			"type" : "number"
		},
		
		"maximum" : {
			"type" : "number"
		},
		
		"exclusiveMinimum" : {
			"type" : "boolean",
			"default" : false
		},
		
		"exclusiveMaximum" : {
			"type" : "boolean",
			"default" : false
		},
		
		"minItems" : {
			"type" : "integer",
			"minimum" : 0,
			"default" : 0
		},
		
		"maxItems" : {
			"type" : "integer",
			"minimum" : 0
		},
		
		"uniqueItems" : {
			"type" : "boolean",
			"default" : false
		},
		
		"pattern" : {
			"type" : "string",
			"format" : "regex"
		},
		
		"minLength" : {
			"type" : "integer",
			"minimum" : 0,
			"default" : 0
		},
		
		"maxLength" : {
			"type" : "integer"
		},
		
		"enum" : {
			"type" : "array",
			"minItems" : 1,
			"uniqueItems" : true
		},
		
		"default" : {
			"type" : "any"
		},
		
		"title" : {
			"type" : "string"
		},
		
		"description" : {
			"type" : "string"
		},
		
		"format" : {
			"type" : "string"
		},
		
		"divisibleBy" : {
			"type" : "number",
			"minimum" : 0,
			"exclusiveMinimum" : true,
			"default" : 1
		},
		
		"disallow" : {
			"type" : ["string", "array"],
			"items" : {
				"type" : ["string", {"$ref" : "#"}]
			},
			"uniqueItems" : true
		},
		
		"extends" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"default" : {}
		},
		
		"id" : {
			"type" : "string",
			"format" : "uri"
		},
		
		"$ref" : {
			"type" : "string",
			"format" : "uri"
		},
		
		"$schema" : {
			"type" : "string",
			"format" : "uri"
		}
	},
	
	"dependencies" : {
		"exclusiveMinimum" : "minimum",
		"exclusiveMaximum" : "maximum"
	},
	
	"default" : {}
})EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT3:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-03/hyper-schema#",
	"extends" : {"$ref" : "http://json-schema.org/draft-03/schema#"},
	"id" : "http://json-schema.org/draft-03/hyper-schema#",

	"properties" : {
		"links" : {
			"type" : "array",
			"items" : {"$ref" : "http://json-schema.org/draft-03/links#"}
		},
		
		"fragmentResolution" : {
			"type" : "string",
			"default" : "slash-delimited"
		},
		
		"root" : {
			"type" : "boolean",
			"default" : false
		},
		
		"readonly" : {
			"type" : "boolean",
			"default" : false
		},
		
		"contentEncoding" : {
			"type" : "string"
		},
		
		"pathStart" : {
			"type" : "string",
			"format" : "uri"
		},
		
		"mediaType" : {
			"type" : "string",
			"format" : "media-type"
		}
	},
	
	"links" : [
		{
			"href" : "{id}",
			"rel" : "self"
		},
		
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		}
	],
	
	"fragmentResolution" : "slash-delimited"
}
)EOF");
    case KnownSchema::LINKS_DRAFT3:
      return sourcemeta::core::parse_json(R"EOF({
	"$schema" : "http://json-schema.org/draft-03/hyper-schema#",
	"id" : "http://json-schema.org/draft-03/links#",
	"type" : "object",
	
	"properties" : {
		"href" : {
			"type" : "string",
			"required" : true,
			"format" : "link-description-object-template"
		},
		
		"rel" : {
			"type" : "string",
			"required" : true
		},
		
		"targetSchema" : {"$ref" : "http://json-schema.org/draft-03/hyper-schema#"},
		
		"method" : {
			"type" : "string",
			"default" : "GET"
		},
		
		"enctype" : {
			"type" : "string",
			"requires" : "method"
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "http://json-schema.org/draft-03/hyper-schema#"}
		}
	}
})EOF");
    case KnownSchema::JSON_REF_DRAFT3:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-03/hyper-schema#",
	"id" : "http://json-schema.org/draft-03/json-ref#",
	
	"additionalItems" : {"$ref" : "#"},
	"additionalProperties" : {"$ref" : "#"},
	
	"links" : [
		{
			"href" : "{id}",
			"rel" : "self"
		},
		
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		}
	],
	
	"fragmentResolution" : "dot-delimited"
})EOF");
    case KnownSchema::JSONSCHEMA_DRAFT2:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-02/hyper-schema#",
	"id" : "http://json-schema.org/draft-02/schema#",
	"type" : "object",
	
	"properties" : {
		"type" : {
			"type" : ["string", "array"],
			"items" : {
				"type" : ["string", {"$ref" : "#"}]
			},
			"optional" : true,
			"uniqueItems" : true,
			"default" : "any"
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		},
		
		"items" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		},
		
		"optional" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"additionalProperties" : {
			"type" : [{"$ref" : "#"}, "boolean"],
			"optional" : true,
			"default" : {}
		},
		
		"requires" : {
			"type" : ["string", {"$ref" : "#"}],
			"optional" : true
		},
		
		"minimum" : {
			"type" : "number",
			"optional" : true
		},
		
		"maximum" : {
			"type" : "number",
			"optional" : true
		},
		
		"minimumCanEqual" : {
			"type" : "boolean",
			"optional" : true,
			"requires" : "minimum",
			"default" : true
		},
		
		"maximumCanEqual" : {
			"type" : "boolean",
			"optional" : true,
			"requires" : "maximum",
			"default" : true
		},
		
		"minItems" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0,
			"default" : 0
		},
		
		"maxItems" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0
		},
		
		"uniqueItems" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"pattern" : {
			"type" : "string",
			"optional" : true,
			"format" : "regex"
		},
		
		"minLength" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0,
			"default" : 0
		},
		
		"maxLength" : {
			"type" : "integer",
			"optional" : true
		},
		
		"enum" : {
			"type" : "array",
			"optional" : true,
			"minItems" : 1,
			"uniqueItems" : true
		},
		
		"title" : {
			"type" : "string",
			"optional" : true
		},
		
		"description" : {
			"type" : "string",
			"optional" : true
		},
		
		"format" : {
			"type" : "string",
			"optional" : true
		},
		
		"contentEncoding" : {
			"type" : "string",
			"optional" : true
		},
		
		"default" : {
			"type" : "any",
			"optional" : true
		},
		
		"divisibleBy" : {
			"type" : "number",
			"minimum" : 0,
			"minimumCanEqual" : false,
			"optional" : true,
			"default" : 1
		},
		
		"disallow" : {
			"type" : ["string", "array"],
			"items" : {"type" : "string"},
			"optional" : true,
			"uniqueItems" : true
		},
		
		"extends" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		}
	},
	
	"optional" : true,
	"default" : {}
})EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT2:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-02/hyper-schema#",
	"id" : "http://json-schema.org/draft-02/hyper-schema#",

	"properties" : {
		"links" : {
			"type" : "array",
			"items" : {"$ref" : "http://json-schema.org/draft-02/links#"},
			"optional" : true
		},
		
		"fragmentResolution" : {
			"type" : "string",
			"optional" : true,
			"default" : "slash-delimited"
		},
		
		"root" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"readonly" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"pathStart" : {
			"type" : "string",
			"optional" : true,
			"format" : "uri"
		},
		
		"mediaType" : {
			"type" : "string",
			"optional" : true,
			"format" : "media-type"
		},
		
		"alternate" : {
			"type" : "array",
			"items" : {"$ref" : "#"},
			"optional" : true
		}
	},
	
	"links" : [
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		},
		
		{
			"href" : "{id}",
			"rel" : "self"
		}
	],
	
	"fragmentResolution" : "slash-delimited",
	"extends" : {"$ref" : "http://json-schema.org/draft-02/schema#"}
})EOF");
    case KnownSchema::LINKS_DRAFT2:
      return sourcemeta::core::parse_json(R"EOF({
	"$schema" : "http://json-schema.org/draft-02/hyper-schema#",
	"id" : "http://json-schema.org/draft-02/links#",
	"type" : "object",
	
	"properties" : {
		"href" : {
			"type" : "string"
		},
		
		"rel" : {
			"type" : "string"
		},
		
		"targetSchema" : {"$ref" : "http://json-schema.org/draft-02/hyper-schema#"},
		
		"method" : {
			"type" : "string",
			"default" : "GET",
			"optional" : true
		},
		
		"enctype" : {
			"type" : "string",
			"requires" : "method",
			"optional" : true
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "http://json-schema.org/draft-02/hyper-schema#"},
			"optional" : true
		}
	}
})EOF");
    case KnownSchema::JSON_REF_DRAFT2:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-02/hyper-schema#",
	"id" : "http://json-schema.org/draft-02/json-ref#",
	
	"items" : {"$ref" : "#"},
	"additionalProperties" : {"$ref" : "#"},
	
	"links" : [
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		},
		
		{
			"href" : "{id}",
			"rel" : "self"
		}
	],
	
	"fragmentResolution" : "dot-delimited"
})EOF");
    case KnownSchema::JSONSCHEMA_DRAFT1:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-01/hyper-schema#",
	"id" : "http://json-schema.org/draft-01/schema#",
	"type" : "object",
	
	"properties" : {
		"type" : {
			"type" : ["string", "array"],
			"items" : {
				"type" : ["string", {"$ref" : "#"}]
			},
			"optional" : true,
			"default" : "any"
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		},
		
		"items" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		},
		
		"optional" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"additionalProperties" : {
			"type" : [{"$ref" : "#"}, "boolean"],
			"optional" : true,
			"default" : {}
		},
		
		"requires" : {
			"type" : ["string", {"$ref" : "#"}],
			"optional" : true
		},
		
		"minimum" : {
			"type" : "number",
			"optional" : true
		},
		
		"maximum" : {
			"type" : "number",
			"optional" : true
		},
		
		"minimumCanEqual" : {
			"type" : "boolean",
			"optional" : true,
			"requires" : "minimum",
			"default" : true
		},
		
		"maximumCanEqual" : {
			"type" : "boolean",
			"optional" : true,
			"requires" : "maximum",
			"default" : true
		},
		
		"minItems" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0,
			"default" : 0
		},
		
		"maxItems" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0
		},
		
		"pattern" : {
			"type" : "string",
			"optional" : true,
			"format" : "regex"
		},
		
		"minLength" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0,
			"default" : 0
		},
		
		"maxLength" : {
			"type" : "integer",
			"optional" : true
		},
		
		"enum" : {
			"type" : "array",
			"optional" : true,
			"minItems" : 1
		},
		
		"title" : {
			"type" : "string",
			"optional" : true
		},
		
		"description" : {
			"type" : "string",
			"optional" : true
		},
		
		"format" : {
			"type" : "string",
			"optional" : true
		},
		
		"contentEncoding" : {
			"type" : "string",
			"optional" : true
		},
		
		"default" : {
			"type" : "any",
			"optional" : true
		},
		
		"maxDecimal" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0
		},
		
		"disallow" : {
			"type" : ["string", "array"],
			"items" : {"type" : "string"},
			"optional" : true
		},
		
		"extends" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		}
	},
	
	"optional" : true,
	"default" : {}
})EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT1:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-01/hyper-schema#",
	"id" : "http://json-schema.org/draft-01/hyper-schema#",

	"properties" : {
		"links" : {
			"type" : "array",
			"items" : {"$ref" : "http://json-schema.org/draft-01/links#"},
			"optional" : true
		},
		
		"fragmentResolution" : {
			"type" : "string",
			"optional" : true,
			"default" : "dot-delimited"
		},
		
		"root" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"readonly" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"pathStart" : {
			"type" : "string",
			"optional" : true,
			"format" : "uri"
		},
		
		"mediaType" : {
			"type" : "string",
			"optional" : true,
			"format" : "media-type"
		},
		
		"alternate" : {
			"type" : "array",
			"items" : {"$ref" : "#"},
			"optional" : true
		}
	},
	
	"links" : [
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		},
		
		{
			"href" : "{id}",
			"rel" : "self"
		}
	],
	
	"fragmentResolution" : "dot-delimited",
	"extends" : {"$ref" : "http://json-schema.org/draft-01/schema#"}
})EOF");
    case KnownSchema::LINKS_DRAFT1:
      return sourcemeta::core::parse_json(R"EOF({
	"$schema" : "http://json-schema.org/draft-01/hyper-schema#",
	"id" : "http://json-schema.org/draft-01/links#",
	"type" : "object",
	
	"properties" : {
		"href" : {
			"type" : "string"
		},
		
		"rel" : {
			"type" : "string"
		},
		
		"method" : {
			"type" : "string",
			"default" : "GET",
			"optional" : true
		},
		
		"enctype" : {
			"type" : "string",
			"requires" : "method",
			"optional" : true
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "http://json-schema.org/draft-01/hyper-schema#"},
			"optional" : true
		}
	}
})EOF");
    case KnownSchema::JSON_REF_DRAFT1:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-01/hyper-schema#",
	"id" : "http://json-schema.org/draft-01/json-ref#",
	
	"items" : {"$ref" : "#"},
	"additionalProperties" : {"$ref" : "#"},
	
	"links" : [
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		},
		
		{
			"href" : "{id}",
			"rel" : "self"
		}
	],
	
	"fragmentResolution" : "dot-delimited"
})EOF");
    case KnownSchema::JSONSCHEMA_DRAFT0:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-00/hyper-schema#",
	"id" : "http://json-schema.org/draft-00/schema#",
	"type" : "object",
	
	"properties" : {
		"type" : {
			"type" : ["string", "array"],
			"items" : {
				"type" : ["string", {"$ref" : "#"}]
			},
			"optional" : true,
			"default" : "any"
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		},
		
		"items" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		},
		
		"optional" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"additionalProperties" : {
			"type" : [{"$ref" : "#"}, "boolean"],
			"optional" : true,
			"default" : {}
		},
		
		"requires" : {
			"type" : ["string", {"$ref" : "#"}],
			"optional" : true
		},
		
		"minimum" : {
			"type" : "number",
			"optional" : true
		},
		
		"maximum" : {
			"type" : "number",
			"optional" : true
		},
		
		"minimumCanEqual" : {
			"type" : "boolean",
			"optional" : true,
			"requires" : "minimum",
			"default" : true
		},
		
		"maximumCanEqual" : {
			"type" : "boolean",
			"optional" : true,
			"requires" : "maximum",
			"default" : true
		},
		
		"minItems" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0,
			"default" : 0
		},
		
		"maxItems" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0
		},
		
		"pattern" : {
			"type" : "string",
			"optional" : true,
			"format" : "regex"
		},
		
		"minLength" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0,
			"default" : 0
		},
		
		"maxLength" : {
			"type" : "integer",
			"optional" : true
		},
		
		"enum" : {
			"type" : "array",
			"optional" : true,
			"minItems" : 1
		},
		
		"title" : {
			"type" : "string",
			"optional" : true
		},
		
		"description" : {
			"type" : "string",
			"optional" : true
		},
		
		"format" : {
			"type" : "string",
			"optional" : true
		},
		
		"contentEncoding" : {
			"type" : "string",
			"optional" : true
		},
		
		"default" : {
			"type" : "any",
			"optional" : true
		},
		
		"maxDecimal" : {
			"type" : "integer",
			"optional" : true,
			"minimum" : 0
		},
		
		"disallow" : {
			"type" : ["string", "array"],
			"items" : {"type" : "string"},
			"optional" : true
		},
		
		"extends" : {
			"type" : [{"$ref" : "#"}, "array"],
			"items" : {"$ref" : "#"},
			"optional" : true,
			"default" : {}
		}
	},
	
	"optional" : true,
	"default" : {}
})EOF");
    case KnownSchema::HYPERSCHEMA_DRAFT0:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-00/hyper-schema#",
	"id" : "http://json-schema.org/draft-00/hyper-schema#",

	"properties" : {
		"links" : {
			"type" : "array",
			"items" : {"$ref" : "http://json-schema.org/draft-00/links#"},
			"optional" : true
		},
		
		"fragmentResolution" : {
			"type" : "string",
			"optional" : true,
			"default" : "dot-delimited"
		},
		
		"root" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"readonly" : {
			"type" : "boolean",
			"optional" : true,
			"default" : false
		},
		
		"pathStart" : {
			"type" : "string",
			"optional" : true,
			"format" : "uri"
		},
		
		"mediaType" : {
			"type" : "string",
			"optional" : true,
			"format" : "media-type"
		},
		
		"alternate" : {
			"type" : "array",
			"items" : {"$ref" : "#"},
			"optional" : true
		}
	},
	
	"links" : [
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		},
		
		{
			"href" : "{id}",
			"rel" : "self"
		}
	],
	
	"fragmentResolution" : "dot-delimited",
	"extends" : {"$ref" : "http://json-schema.org/draft-00/schema#"}
})EOF");
    case KnownSchema::LINKS_DRAFT0:
      return sourcemeta::core::parse_json(R"EOF({
	"$schema" : "http://json-schema.org/draft-00/hyper-schema#",
	"id" : "http://json-schema.org/draft-00/links#",
	"type" : "object",
	
	"properties" : {
		"href" : {
			"type" : "string"
		},
		
		"rel" : {
			"type" : "string"
		},
		
		"method" : {
			"type" : "string",
			"default" : "GET",
			"optional" : true
		},
		
		"enctype" : {
			"type" : "string",
			"requires" : "method",
			"optional" : true
		},
		
		"properties" : {
			"type" : "object",
			"additionalProperties" : {"$ref" : "http://json-schema.org/draft-00/hyper-schema#"},
			"optional" : true
		}
	}
})EOF");
    case KnownSchema::JSON_REF_DRAFT0:
      return sourcemeta::core::parse_json(
          R"EOF({
	"$schema" : "http://json-schema.org/draft-00/hyper-schema#",
	"id" : "http://json-schema.org/draft-00/json-ref#",
	
	"items" : {"$ref" : "#"},
	"additionalProperties" : {"$ref" : "#"},
	
	"links" : [
		{
			"href" : "{$ref}",
			"rel" : "full"
		},
		
		{
			"href" : "{$schema}",
			"rel" : "describedby"
		},
		
		{
			"href" : "{id}",
			"rel" : "self"
		}
	],
	
	"fragmentResolution" : "dot-delimited"
})EOF");
    case KnownSchema::OAS_3_2_DIALECT_2025_09_17:
      return sourcemeta::core::parse_json(
          R"EOF({
  "$id": "https://spec.openapis.org/oas/3.2/dialect/2025-09-17",
  "$schema": "https://json-schema.org/draft/2020-12/schema",
  "title": "OpenAPI 3.2 Schema Object Dialect",
  "description": "A JSON Schema dialect describing schemas found in OpenAPI v3.2.x Descriptions",
  "$dynamicAnchor": "meta",
  "$vocabulary": {
    "https://json-schema.org/draft/2020-12/vocab/applicator": true,
    "https://json-schema.org/draft/2020-12/vocab/content": true,
    "https://json-schema.org/draft/2020-12/vocab/core": true,
    "https://json-schema.org/draft/2020-12/vocab/format-annotation": true,
    "https://json-schema.org/draft/2020-12/vocab/meta-data": true,
    "https://json-schema.org/draft/2020-12/vocab/unevaluated": true,
    "https://json-schema.org/draft/2020-12/vocab/validation": true,
    "https://spec.openapis.org/oas/3.2/vocab/base": false
  },
  "allOf": [
    {
      "$ref": "https://json-schema.org/draft/2020-12/schema"
    },
    {
      "$ref": "https://spec.openapis.org/oas/3.2/meta/2025-09-17"
    }
  ]
}
)EOF");
    case KnownSchema::OAS_3_2_META_2025_09_17:
      return sourcemeta::core::parse_json(
          R"EOF({
  "$id": "https://spec.openapis.org/oas/3.2/meta/2025-09-17",
  "$schema": "https://json-schema.org/draft/2020-12/schema",
  "title": "OAS Base Vocabulary",
  "description": "A JSON Schema Vocabulary used in the OpenAPI JSON Schema Dialect",
  "$dynamicAnchor": "meta",
  "$vocabulary": {
    "https://spec.openapis.org/oas/3.2/vocab/base": true
  },
  "type": [
    "object",
    "boolean"
  ],
  "properties": {
    "discriminator": {
      "$ref": "#/$defs/discriminator"
    },
    "example": {
      "deprecated": true
    },
    "externalDocs": {
      "$ref": "#/$defs/external-docs"
    },
    "xml": {
      "$ref": "#/$defs/xml"
    }
  },
  "$defs": {
    "discriminator": {
      "$ref": "#/$defs/extensible",
      "properties": {
        "mapping": {
          "additionalProperties": {
            "type": "string"
          },
          "type": "object"
        },
        "defaultMapping": {
          "type": "string"
        },
        "propertyName": {
          "type": "string"
        }
      },
      "type": "object",
      "unevaluatedProperties": false
    },
    "extensible": {
      "patternProperties": {
        "^x-": true
      }
    },
    "external-docs": {
      "$ref": "#/$defs/extensible",
      "properties": {
        "description": {
          "type": "string"
        },
        "url": {
          "format": "uri-reference",
          "type": "string"
        }
      },
      "required": [
        "url"
      ],
      "type": "object",
      "unevaluatedProperties": false
    },
    "xml": {
      "$ref": "#/$defs/extensible",
      "properties": {
        "nodeType": {
          "type": "string",
          "enum": [
            "element",
            "attribute",
            "text",
            "cdata",
            "none"
          ]
        },
        "name": {
          "type": "string"
        },
        "namespace": {
          "format": "iri",
          "type": "string"
        },
        "prefix": {
          "type": "string"
        },
        "attribute": {
          "type": "boolean",
          "deprecated": true
        },
        "wrapped": {
          "type": "boolean",
          "deprecated": true
        }
      },
      "type": "object",
      "dependentSchemas": {
        "nodeType": {
          "properties": {
            "attribute": false,
            "wrapped": false
          }
        }
      },
      "unevaluatedProperties": false
    }
  }
}
)EOF");
    case KnownSchema::OAS_3_1_DIALECT_BASE:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$id": "https://spec.openapis.org/oas/3.1/dialect/base",
    "$schema": "https://json-schema.org/draft/2020-12/schema",

    "title": "OpenAPI 3.1 Schema Object Dialect",
    "description": "A JSON Schema dialect describing schemas found in OpenAPI documents",

    "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true,
        "https://json-schema.org/draft/2020-12/vocab/unevaluated": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true,
        "https://json-schema.org/draft/2020-12/vocab/meta-data": true,
        "https://json-schema.org/draft/2020-12/vocab/format-annotation": true,
        "https://json-schema.org/draft/2020-12/vocab/content": true,
        "https://spec.openapis.org/oas/3.1/vocab/base": false
    },

    "$dynamicAnchor": "meta",

    "allOf": [
        { "$ref": "https://json-schema.org/draft/2020-12/schema" },
        { "$ref": "https://spec.openapis.org/oas/3.1/meta/base" }
    ]
}
)EOF");
    case KnownSchema::OAS_3_1_META_BASE:
      return sourcemeta::core::parse_json(
          R"EOF({
    "$id": "https://spec.openapis.org/oas/3.1/meta/base",
    "$schema": "https://json-schema.org/draft/2020-12/schema",

    "title": "OAS Base vocabulary",
    "description": "A JSON Schema Vocabulary used in the OpenAPI Schema Dialect",

    "$vocabulary": {
        "https://spec.openapis.org/oas/3.1/vocab/base": true
    },

    "$dynamicAnchor": "meta",

    "type": ["object", "boolean"],
    "properties": {
        "example": true,
        "discriminator": { "$ref": "#/$defs/discriminator" },
        "externalDocs": { "$ref": "#/$defs/external-docs" },
        "xml": { "$ref": "#/$defs/xml" }
    },

    "$defs": {
        "extensible": {
            "patternProperties": {
                "^x-": true
            }
        },

        "discriminator": {
            "$ref": "#/$defs/extensible",
            "type": "object",
            "properties": {
                "propertyName": {
                    "type": "string"
                },
                "mapping": {
                    "type": "object",
                    "additionalProperties": {
                        "type": "string"
                    }
                }
            },
            "required": ["propertyName"],
            "unevaluatedProperties": false
        },

        "external-docs": {
            "$ref": "#/$defs/extensible",
            "type": "object",
            "properties": {
                "url": {
                    "type": "string",
                    "format": "uri-reference"
                },
                "description": {
                    "type": "string"
                }
            },
            "required": ["url"],
            "unevaluatedProperties": false
        },

        "xml": {
            "$ref": "#/$defs/extensible",
            "type": "object",
            "properties": {
                "name": {
                    "type": "string"
                },
                "namespace": {
                    "type": "string",
                    "format": "uri"
                },
                "prefix": {
                    "type": "string"
                },
                "attribute": {
                    "type": "boolean"
                },
                "wrapped": {
                    "type": "boolean"
                }
            },
            "unevaluatedProperties": false
        }
    }
}
)EOF");
    case KnownSchema::UNKNOWN:
      return std::nullopt;
  }

  return std::nullopt;
}

auto sourcemeta::blaze::is_known_schema(
    const std::string_view identifier) noexcept -> bool {
  return parse_identifier(identifier) != KnownSchema::UNKNOWN;
}

auto sourcemeta::blaze::is_official_schema(
    const std::string_view identifier) noexcept -> bool {
  switch (parse_identifier(identifier)) {
    case KnownSchema::JSONSCHEMA_2020_12:
    case KnownSchema::HYPERSCHEMA_2020_12:
    case KnownSchema::JSONSCHEMA_2020_12_APPLICATOR:
    case KnownSchema::JSONSCHEMA_2020_12_CONTENT:
    case KnownSchema::JSONSCHEMA_2020_12_CORE:
    case KnownSchema::JSONSCHEMA_2020_12_FORMAT_ANNOTATION:
    case KnownSchema::JSONSCHEMA_2020_12_FORMAT_ASSERTION:
    case KnownSchema::JSONSCHEMA_2020_12_HYPER_SCHEMA:
    case KnownSchema::JSONSCHEMA_2020_12_META_DATA:
    case KnownSchema::JSONSCHEMA_2020_12_UNEVALUATED:
    case KnownSchema::JSONSCHEMA_2020_12_VALIDATION:
    case KnownSchema::LINKS_2020_12:
    case KnownSchema::JSONSCHEMA_2020_12_OUTPUT:
    case KnownSchema::JSONSCHEMA_2019_09:
    case KnownSchema::HYPERSCHEMA_2019_09:
    case KnownSchema::JSONSCHEMA_2019_09_APPLICATOR:
    case KnownSchema::JSONSCHEMA_2019_09_CONTENT:
    case KnownSchema::JSONSCHEMA_2019_09_CORE:
    case KnownSchema::JSONSCHEMA_2019_09_FORMAT:
    case KnownSchema::JSONSCHEMA_2019_09_HYPER_SCHEMA:
    case KnownSchema::JSONSCHEMA_2019_09_META_DATA:
    case KnownSchema::JSONSCHEMA_2019_09_VALIDATION:
    case KnownSchema::LINKS_2019_09:
    case KnownSchema::JSONSCHEMA_2019_09_OUTPUT:
    case KnownSchema::HYPERSCHEMA_2019_09_OUTPUT:
    case KnownSchema::JSONSCHEMA_DRAFT7:
    case KnownSchema::HYPERSCHEMA_DRAFT7:
    case KnownSchema::LINKS_DRAFT7:
    case KnownSchema::HYPERSCHEMA_DRAFT7_OUTPUT:
    case KnownSchema::JSONSCHEMA_DRAFT6:
    case KnownSchema::HYPERSCHEMA_DRAFT6:
    case KnownSchema::LINKS_DRAFT6:
    case KnownSchema::JSONSCHEMA_DRAFT4:
    case KnownSchema::HYPERSCHEMA_DRAFT4:
    case KnownSchema::LINKS_DRAFT4:
    case KnownSchema::JSONSCHEMA_DRAFT3:
    case KnownSchema::HYPERSCHEMA_DRAFT3:
    case KnownSchema::LINKS_DRAFT3:
    case KnownSchema::JSON_REF_DRAFT3:
    case KnownSchema::JSONSCHEMA_DRAFT2:
    case KnownSchema::HYPERSCHEMA_DRAFT2:
    case KnownSchema::LINKS_DRAFT2:
    case KnownSchema::JSON_REF_DRAFT2:
    case KnownSchema::JSONSCHEMA_DRAFT1:
    case KnownSchema::HYPERSCHEMA_DRAFT1:
    case KnownSchema::LINKS_DRAFT1:
    case KnownSchema::JSON_REF_DRAFT1:
    case KnownSchema::JSONSCHEMA_DRAFT0:
    case KnownSchema::HYPERSCHEMA_DRAFT0:
    case KnownSchema::LINKS_DRAFT0:
    case KnownSchema::JSON_REF_DRAFT0:
      return true;
    case KnownSchema::OAS_3_2_DIALECT_2025_09_17:
    case KnownSchema::OAS_3_2_META_2025_09_17:
    case KnownSchema::OAS_3_1_DIALECT_BASE:
    case KnownSchema::OAS_3_1_META_BASE:
    case KnownSchema::UNKNOWN:
      return false;
  }

  return false;
}
