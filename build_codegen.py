import os
import subprocess
import sys

# 1. Gather include directories
dummy_dir = os.path.abspath("build/dummy_includes")
include_dirs = [
    dummy_dir,
    "vendor/core/src/core/unicode/include",
]

# Find all include directories under vendor/core/src
for root, dirs, files in os.walk("vendor/core/src"):
    if os.path.basename(root) == "include":
        include_dirs.append(root)

# Gather source files to compile
source_dirs = [
    "vendor/core/src/lang/io",
    "vendor/core/src/lang/numeric",
    "vendor/core/src/lang/options",
    "vendor/core/src/lang/text",
]

source_files = ["vendor/core/src/core/unicode/codegen.cc"]
excluded_files = {"spawn.cc", "stacktrace.cc"}

for sdir in source_dirs:
    for file in os.listdir(sdir):
        if file.endswith(".cc") and file not in excluded_files:
            source_files.append(os.path.join(sdir, file))

# MinGW G++ compiler path
gpp_path = r"C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\bin\g++.exe"

# Construct compilation command
cmd = [gpp_path, "-std=c++2a", "-fconcepts", "-O3", "-Wall", "-DNOMINMAX", "-o", "unicode_codegen.exe"]

for idir in include_dirs:
    cmd.append(f"-I{idir}")

cmd.extend(source_files)

print(f"Compiling {len(source_files)} source files for unicode_codegen...")
print("Running command: " + " ".join(cmd))

result = subprocess.run(cmd, capture_output=True, text=True)

if result.returncode != 0:
    print("Compilation of unicode_codegen FAILED!")
    print("STDOUT:")
    print(result.stdout)
    print("STDERR:")
    print(result.stderr)
    sys.exit(result.returncode)

print("unicode_codegen compiled successfully! Running to generate unicode_data.h...")

# Run to generate unicode_data.h
ucd_dir = "vendor/core/vendor/unicodetools/unicodetools/data/ucd/dev"
output_h = "vendor/core/src/core/unicode/unicode_data.h"

run_cmd = [
    "unicode_codegen.exe",
    output_h,
    os.path.join(ucd_dir, "PropertyValueAliases.txt"),
    os.path.join(ucd_dir, "extracted/DerivedCombiningClass.txt"),
    os.path.join(ucd_dir, "extracted/DerivedJoiningType.txt"),
    os.path.join(ucd_dir, "extracted/DerivedBidiClass.txt"),
    os.path.join(ucd_dir, "Scripts.txt"),
    os.path.join(ucd_dir, "extracted/DerivedGeneralCategory.txt"),
    os.path.join(ucd_dir, "DerivedNormalizationProps.txt"),
    os.path.join(ucd_dir, "UnicodeData.txt"),
    os.path.join(ucd_dir, "CompositionExclusions.txt")
]

print("Running command: " + " ".join(run_cmd))
run_result = subprocess.run(run_cmd, capture_output=True, text=True)

if run_result.returncode != 0:
    print("Execution FAILED!")
    print("STDOUT:")
    print(run_result.stdout)
    print("STDERR:")
    print(run_result.stderr)
    sys.exit(run_result.returncode)

print("unicode_data.h generated successfully!")
