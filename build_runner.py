import os
import subprocess
import sys

# Define include directories
include_dirs = [
    "src/foundation/include",
    "src/frame/include",
    "src/bundle/include",
    "src/format/include",
    "src/compiler/include",
    "src/evaluator/include",
]

# Find all include directories under vendor/core/src
for root, dirs, files in os.walk("vendor/core/src"):
    if os.path.basename(root) == "include":
        include_dirs.append(root)

# Define source subdirectories to compile
source_dirs = [
    "src/foundation",
    "src/frame",
    "src/bundle",
    "src/format",
    "src/compiler",
    "src/evaluator",
    "vendor/core/src/core/json",
    "vendor/core/src/core/jsonpointer",
    "vendor/core/src/core/uri",
    "vendor/core/src/lang/io",
    "vendor/core/src/lang/numeric",
    "vendor/core/src/lang/options",
    "vendor/core/src/lang/process",
    "vendor/core/src/lang/stacktrace",
    "vendor/core/src/lang/text",
]

source_files = ["run_benchmarks.cpp"]

# Gather all .cc files in the source directories
for sdir in source_dirs:
    if not os.path.exists(sdir):
        continue
    for file in os.listdir(sdir):
        if file.endswith(".cc"):
            # Skip templates or input files that are not compiled directly
            if file.endswith(".in.cc"):
                continue
            # Skip test runner and test parser files
            if sdir == "src/test" or file.startswith("test_") or file.endswith("_test.cc"):
                continue
            source_files.append(os.path.join(sdir, file))

# Construct cl command
cmd = ["cl", "/EHsc", "/std:c++latest", "/DNOMINMAX", "/D_CRT_SECURE_NO_WARNINGS", "/O2"]

# Add include options
for idir in include_dirs:
    cmd.append(f"/I{idir}")

# Add output executable name
cmd.append("/Ferun_benchmarks.exe")

# Add source files
cmd.extend(source_files)

print(f"Compiling {len(source_files)} source files...")
print("Running command: " + " ".join(cmd))

# Run cl compiler
result = subprocess.run(cmd, capture_output=True, text=True)

if result.returncode != 0:
    print("Compilation FAILED!")
    print("STDOUT:")
    print(result.stdout)
    print("STDERR:")
    print(result.stderr)
    sys.exit(result.returncode)

print("Compilation successful! Running run_benchmarks.exe...")
run_result = subprocess.run(["run_benchmarks.exe"], capture_output=True, text=True)

print("EXECUTION OUTPUT:")
print(run_result.stdout)
if run_result.stderr:
    print("EXECUTION STDERR:")
    print(run_result.stderr)
