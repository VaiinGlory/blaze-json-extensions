import os

# Map CMake placeholder names to their corresponding files in the vendor directory
mappings = {
    # 2020-12
    "METASCHEMA_JSONSCHEMA_2020_12": "vendor/jsonschema-2020-12/schema.json",
    "METASCHEMA_HYPERSCHEMA_2020_12": "vendor/jsonschema-2020-12/hyper-schema.json",
    "METASCHEMA_JSONSCHEMA_2020_12_APPLICATOR": "vendor/jsonschema-2020-12/meta/applicator.json",
    "METASCHEMA_JSONSCHEMA_2020_12_CONTENT": "vendor/jsonschema-2020-12/meta/content.json",
    "METASCHEMA_JSONSCHEMA_2020_12_CORE": "vendor/jsonschema-2020-12/meta/core.json",
    "METASCHEMA_JSONSCHEMA_2020_12_FORMAT_ANNOTATION": "vendor/jsonschema-2020-12/meta/format-annotation.json",
    "METASCHEMA_JSONSCHEMA_2020_12_FORMAT_ASSERTION": "vendor/jsonschema-2020-12/meta/format-assertion.json",
    "METASCHEMA_JSONSCHEMA_2020_12_HYPER_SCHEMA": "vendor/jsonschema-2020-12/meta/hyper-schema.json",
    "METASCHEMA_JSONSCHEMA_2020_12_META_DATA": "vendor/jsonschema-2020-12/meta/meta-data.json",
    "METASCHEMA_JSONSCHEMA_2020_12_UNEVALUATED": "vendor/jsonschema-2020-12/meta/unevaluated.json",
    "METASCHEMA_JSONSCHEMA_2020_12_VALIDATION": "vendor/jsonschema-2020-12/meta/validation.json",
    "METASCHEMA_LINKS_2020_12": "vendor/jsonschema-2020-12/links.json",
    "METASCHEMA_JSONSCHEMA_2020_12_OUTPUT": "vendor/jsonschema-2020-12/output/schema.json",
    
    # 2019-09
    "METASCHEMA_JSONSCHEMA_2019_09": "vendor/jsonschema-2019-09/schema.json",
    "METASCHEMA_HYPERSCHEMA_2019_09": "vendor/jsonschema-2019-09/hyper-schema.json",
    "METASCHEMA_JSONSCHEMA_2019_09_APPLICATOR": "vendor/jsonschema-2019-09/meta/applicator.json",
    "METASCHEMA_JSONSCHEMA_2019_09_CONTENT": "vendor/jsonschema-2019-09/meta/content.json",
    "METASCHEMA_JSONSCHEMA_2019_09_CORE": "vendor/jsonschema-2019-09/meta/core.json",
    "METASCHEMA_JSONSCHEMA_2019_09_FORMAT": "vendor/jsonschema-2019-09/meta/format.json",
    "METASCHEMA_JSONSCHEMA_2019_09_HYPER_SCHEMA": "vendor/jsonschema-2019-09/meta/hyper-schema.json",
    "METASCHEMA_JSONSCHEMA_2019_09_META_DATA": "vendor/jsonschema-2019-09/meta/meta-data.json",
    "METASCHEMA_JSONSCHEMA_2019_09_VALIDATION": "vendor/jsonschema-2019-09/meta/validation.json",
    "METASCHEMA_LINKS_2019_09": "vendor/jsonschema-2019-09/links.json",
    "METASCHEMA_JSONSCHEMA_2019_09_OUTPUT": "vendor/jsonschema-2019-09/output/schema.json",
    "METASCHEMA_HYPERSCHEMA_2019_09_OUTPUT": "vendor/jsonschema-2019-09/output/hyper-schema.json",
    
    # Draft 7
    "METASCHEMA_JSONSCHEMA_DRAFT7": "vendor/jsonschema-draft7/schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT7": "vendor/jsonschema-draft7/hyper-schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT7_OUTPUT": "vendor/jsonschema-draft7/hyper-schema-output.json",
    "METASCHEMA_LINKS_DRAFT7": "vendor/jsonschema-draft7/links.json",
    
    # Draft 6
    "METASCHEMA_JSONSCHEMA_DRAFT6": "vendor/jsonschema-draft6/schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT6": "vendor/jsonschema-draft6/hyper-schema.json",
    "METASCHEMA_LINKS_DRAFT6": "vendor/jsonschema-draft6/links.json",
    
    # Draft 4
    "METASCHEMA_JSONSCHEMA_DRAFT4": "vendor/jsonschema-draft4/schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT4": "vendor/jsonschema-draft4/hyper-schema.json",
    "METASCHEMA_LINKS_DRAFT4": "vendor/jsonschema-draft4/links.json",
    
    # Draft 3
    "METASCHEMA_JSONSCHEMA_DRAFT3": "vendor/jsonschema-draft3/schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT3": "vendor/jsonschema-draft3/hyper-schema.json",
    "METASCHEMA_JSON_REF_DRAFT3": "vendor/jsonschema-draft3/json-ref.json",
    "METASCHEMA_LINKS_DRAFT3": "vendor/jsonschema-draft3/links.json",
    
    # Draft 2
    "METASCHEMA_JSONSCHEMA_DRAFT2": "vendor/jsonschema-draft2/schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT2": "vendor/jsonschema-draft2/hyper-schema.json",
    "METASCHEMA_JSON_REF_DRAFT2": "vendor/jsonschema-draft2/json-ref.json",
    "METASCHEMA_LINKS_DRAFT2": "vendor/jsonschema-draft2/links.json",
    
    # Draft 1
    "METASCHEMA_JSONSCHEMA_DRAFT1": "vendor/jsonschema-draft1/schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT1": "vendor/jsonschema-draft1/hyper-schema.json",
    "METASCHEMA_JSON_REF_DRAFT1": "vendor/jsonschema-draft1/json-ref.json",
    "METASCHEMA_LINKS_DRAFT1": "vendor/jsonschema-draft1/links.json",
    
    # Draft 0
    "METASCHEMA_JSONSCHEMA_DRAFT0": "vendor/jsonschema-draft0/schema.json",
    "METASCHEMA_HYPERSCHEMA_DRAFT0": "vendor/jsonschema-draft0/hyper-schema.json",
    "METASCHEMA_JSON_REF_DRAFT0": "vendor/jsonschema-draft0/json-ref.json",
    "METASCHEMA_LINKS_DRAFT0": "vendor/jsonschema-draft0/links.json",
    
    # OpenAPI v3.2
    "OPENAPI_OAS_3_2_DIALECT_2025_09_17": "vendor/openapi/oas/3.2/dialect/2025-09-17",
    "OPENAPI_OAS_3_2_META_2025_09_17": "vendor/openapi/oas/3.2/meta/2025-09-17",
    
    # OpenAPI v3.1
    "OPENAPI_OAS_3_1_DIALECT_BASE": "vendor/openapi/oas/3.1/dialect/base",
    "OPENAPI_OAS_3_1_META_BASE": "vendor/openapi/oas/3.1/meta/base",
}

input_path = "src/foundation/known_resolver.in.cc"
output_path = "src/foundation/known_resolver.cc"

print(f"Reading template from {input_path}")
with open(input_path, "r", encoding="utf-8") as f:
    template_content = f.read()

# Replace placeholders
for key, relative_file_path in mappings.items():
    placeholder = f"@{key}@"
    full_file_path = os.path.join(".", relative_file_path)
    if os.path.exists(full_file_path):
        print(f"Replacing {placeholder} with contents of {full_file_path}")
        with open(full_file_path, "r", encoding="utf-8") as f_sub:
            sub_content = f_sub.read()
        template_content = template_content.replace(placeholder, sub_content)
    else:
        print(f"Warning: File {full_file_path} not found!")

print(f"Writing output to {output_path}")
with open(output_path, "w", encoding="utf-8") as f:
    f.write(template_content)
print("Done!")
