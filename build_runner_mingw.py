import os
import subprocess
import sys

# 1. Create dummy include directories
dummy_dir = os.path.abspath("build/dummy_includes")
blaze_dummy_dir = os.path.join(dummy_dir, "sourcemeta", "blaze")
core_dummy_dir = os.path.join(dummy_dir, "sourcemeta", "core")

os.makedirs(blaze_dummy_dir, exist_ok=True)
os.makedirs(core_dummy_dir, exist_ok=True)

# Generate dummy export headers
blaze_exports = {
    "bundle_export.h": "SOURCEMETA_BLAZE_BUNDLE_EXPORT",
    "foundation_export.h": "SOURCEMETA_BLAZE_FOUNDATION_EXPORT",
    "frame_export.h": "SOURCEMETA_BLAZE_FRAME_EXPORT",
    "format_export.h": "SOURCEMETA_BLAZE_FORMAT_EXPORT",
    "compiler_export.h": "SOURCEMETA_BLAZE_COMPILER_EXPORT",
    "evaluator_export.h": "SOURCEMETA_BLAZE_EVALUATOR_EXPORT",
}

core_exports = {
    "io_export.h": "SOURCEMETA_CORE_IO_EXPORT",
    "json_export.h": "SOURCEMETA_CORE_JSON_EXPORT",
    "ip_export.h": "SOURCEMETA_CORE_IP_EXPORT",
    "uri_export.h": "SOURCEMETA_CORE_URI_EXPORT",
    "jsonpointer_export.h": "SOURCEMETA_CORE_JSONPOINTER_EXPORT",
    "numeric_export.h": "SOURCEMETA_CORE_NUMERIC_EXPORT",
    "options_export.h": "SOURCEMETA_CORE_OPTIONS_EXPORT",
    "process_export.h": "SOURCEMETA_CORE_PROCESS_EXPORT",
    "stacktrace_export.h": "SOURCEMETA_CORE_STACKTRACE_EXPORT",
    "text_export.h": "SOURCEMETA_CORE_TEXT_EXPORT",
    "unicode_export.h": "SOURCEMETA_CORE_UNICODE_EXPORT",
    "regex_export.h": "SOURCEMETA_CORE_REGEX_EXPORT",
    "crypto_export.h": "SOURCEMETA_CORE_CRYPTO_EXPORT",
    "css_export.h": "SOURCEMETA_CORE_CSS_EXPORT",
    "dns_export.h": "SOURCEMETA_CORE_DNS_EXPORT",
    "email_export.h": "SOURCEMETA_CORE_EMAIL_EXPORT",
    "gzip_export.h": "SOURCEMETA_CORE_GZIP_EXPORT",
    "html_export.h": "SOURCEMETA_CORE_HTML_EXPORT",
    "jsonl_export.h": "SOURCEMETA_CORE_JSONL_EXPORT",
    "jsonrpc_export.h": "SOURCEMETA_CORE_JSONRPC_EXPORT",
    "markdown_export.h": "SOURCEMETA_CORE_MARKDOWN_EXPORT",
    "mcp_export.h": "SOURCEMETA_CORE_MCP_EXPORT",
    "punycode_export.h": "SOURCEMETA_CORE_PUNYCODE_EXPORT",
    "semver_export.h": "SOURCEMETA_CORE_SEMVER_EXPORT",
    "uritemplate_export.h": "SOURCEMETA_CORE_URITEMPLATE_EXPORT",
    "yaml_export.h": "SOURCEMETA_CORE_YAML_EXPORT",
}

for filename, macro in blaze_exports.items():
    filepath = os.path.join(blaze_dummy_dir, filename)
    with open(filepath, "w", encoding="utf-8") as f:
        f.write(f"#ifndef {macro}_H\n#define {macro}_H\n#define {macro}\n#endif\n")

for filename, macro in core_exports.items():
    filepath = os.path.join(core_dummy_dir, filename)
    with open(filepath, "w", encoding="utf-8") as f:
        f.write(f"#ifndef {macro}_H\n#define {macro}_H\n#define {macro}\n#endif\n")

# Generate standard header mocks
# C++20 <concepts> mock using Concepts TS syntax ("concept bool") for GCC 9.2.0 compatibility
concepts_path = os.path.join(dummy_dir, "concepts")
with open(concepts_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_CONCEPTS_H
#define DUMMY_CONCEPTS_H

#include <type_traits>

namespace std {
    template <typename From, typename To>
    concept bool convertible_to = std::is_convertible_v<From, To>;

    template <typename T>
    concept bool integral = std::is_integral_v<T>;

    template <typename T>
    concept bool floating_point = std::is_floating_point_v<T>;

    template <typename T, typename U>
    concept bool same_as = std::is_same_v<T, U>;

    template <typename T, typename... Args>
    concept bool constructible_from = std::is_constructible_v<T, Args...>;

    template <typename F, typename... Args>
    concept bool invocable = std::is_invocable_v<F, Args...>;
}

#endif
""")

# C++23 std::unreachable / std::to_underlying mock inside <utility>
utility_path = os.path.join(dummy_dir, "utility")
with open(utility_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_UTILITY_H
#define DUMMY_UTILITY_H

#include_next <utility>

namespace std {
    [[noreturn]] inline void unreachable() {
        __builtin_unreachable();
    }

    template <typename Enum>
    constexpr std::underlying_type_t<Enum> to_underlying(Enum e) noexcept {
        return static_cast<std::underlying_type_t<Enum>>(e);
    }
}

#endif
""")

# C++20 <format> mock
format_path = os.path.join(dummy_dir, "format")
with open(format_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_FORMAT_H
#define DUMMY_FORMAT_H

#include <ostream>
#include <sstream>

namespace std {
    template <typename T, typename CharT = char>
    struct formatter;

    template <typename CharT>
    class basic_format_parse_context {
    public:
        constexpr const CharT* begin() const noexcept { return nullptr; }
    };

    using format_parse_context = basic_format_parse_context<char>;

    template <typename CharT, typename Out>
    class basic_format_context {
    public:
        using char_type = CharT;
        Out out() const { return Out{}; }
    };

    struct dummy_format_output_iterator {
        dummy_format_output_iterator& operator*() { return *this; }
        dummy_format_output_iterator& operator++() { return *this; }
        dummy_format_output_iterator& operator++(int) { return *this; }
        template <typename T>
        dummy_format_output_iterator& operator=(const T&) { return *this; }
    };

    using format_context = basic_format_context<char, dummy_format_output_iterator>;

    template <typename Out, typename... Args>
    Out format_to(Out out, const char*, Args&&...) {
        return out;
    }
}

#endif
""")

# C++20 <algorithm> fold_left / sort mock
algorithm_path = os.path.join(dummy_dir, "algorithm")
with open(algorithm_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_ALGORITHM_H
#define DUMMY_ALGORITHM_H

#include_next <algorithm>

namespace std::ranges {
    template <typename R, typename T, typename F>
    constexpr T fold_left(R&& r, T init, F f) {
        T acc = std::move(init);
        for (auto&& item : r) {
            acc = f(std::move(acc), item);
        }
        return acc;
    }

    template <typename R, typename Comp = std::less<>>
    constexpr void sort(R&& r, Comp comp = Comp{}) {
        std::sort(std::begin(r), std::end(r), comp);
    }

    template <typename R, typename Pred>
    constexpr bool all_of(R&& r, Pred pred) {
        for (auto&& item : r) {
            if (!pred(item)) {
                return false;
            }
        }
        return true;
    }

    template <typename R, typename T>
    constexpr bool contains(R&& r, const T& value) {
        for (auto&& item : r) {
            if (item == value) {
                return true;
            }
        }
        return false;
    }

    template <typename R, typename T>
    constexpr auto find(R&& r, const T& value) {
        return std::find(std::begin(r), std::end(r), value);
    }
}

#endif
""")

# C++20 <span> mock
span_path = os.path.join(dummy_dir, "span")
with open(span_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_SPAN_H
#define DUMMY_SPAN_H

#include <cstddef>
#include <iterator>
#include <type_traits>

namespace std {
    inline constexpr std::size_t dynamic_extent = -1;

    template <typename T, std::size_t Extent = dynamic_extent>
    class span {
    public:
        using element_type = T;
        using value_type = std::remove_cv_t<T>;
        using size_type = std::size_t;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using const_pointer = const T*;
        using reference = T&;
        using const_reference = const T&;
        using iterator = T*;
        using const_iterator = const T*;

        constexpr span() noexcept : ptr_(nullptr), size_(0) {}
        constexpr span(pointer ptr, size_type count) : ptr_(ptr), size_(count) {}
        constexpr span(pointer first, pointer last) : ptr_(first), size_(last - first) {}

        template <typename It, typename = std::enable_if_t<!std::is_convertible_v<It, std::size_t>>>
        constexpr span(It first, It last) : ptr_(first == last ? nullptr : &*first), size_(std::distance(first, last)) {}

        template <std::size_t N>
        constexpr span(element_type (&arr)[N]) noexcept : ptr_(arr), size_(N) {}

        template <typename Container, 
                  typename = decltype(std::declval<Container>().data()),
                  typename = decltype(std::declval<Container>().size()),
                  typename = std::enable_if_t<!std::is_same_v<std::decay_t<Container>, span>>>
        constexpr span(Container&& c) : ptr_(c.data()), size_(c.size()) {}

        constexpr iterator begin() const noexcept { return ptr_; }
        constexpr iterator end() const noexcept { return ptr_ + size_; }
        constexpr pointer data() const noexcept { return ptr_; }
        constexpr size_type size() const noexcept { return size_; }
        constexpr bool empty() const noexcept { return size_ == 0; }
        constexpr reference operator[](size_type idx) const { return ptr_[idx]; }
        constexpr reference front() const { return ptr_[0]; }
        constexpr reference back() const { return ptr_[size_ - 1]; }

    private:
        pointer ptr_;
        size_type size_;
    };

    template <typename It, typename EndOrSize>
    span(It, EndOrSize) -> span<std::remove_reference_t<decltype(*std::declval<It>())>>;

    template <typename Container>
    span(Container&) -> span<typename Container::value_type>;

    template <typename Container>
    span(const Container&) -> span<const typename Container::value_type>;
}

#endif
""")

# C++23 std::byteswap mock inside <bit>
bit_path = os.path.join(dummy_dir, "bit")
with open(bit_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_BIT_H
#define DUMMY_BIT_H

#include_next <bit>
#include <cstddef>

namespace std {
    template <typename T>
    constexpr T byteswap(T value) noexcept {
        union {
            T val;
            unsigned char bytes[sizeof(T)];
        } src, dst;
        src.val = value;
        for (std::size_t i = 0; i < sizeof(T); ++i) {
            dst.bytes[i] = src.bytes[sizeof(T) - 1 - i];
        }
        return dst.val;
    }
}

#endif
""")

# C++20 std::construct_at mock inside <memory>
memory_path = os.path.join(dummy_dir, "memory")
with open(memory_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_MEMORY_H
#define DUMMY_MEMORY_H

#include_next <memory>
#include <new>
#include <utility>

namespace std {
    template <typename T, typename... Args>
    constexpr T* construct_at(T* p, Args&&... args) {
        return ::new (const_cast<void*>(static_cast<const volatile void*>(p))) T(std::forward<Args>(args)...);
    }
}

#endif
""")

# Mock <charconv> for float/double std::to_chars
charconv_path = os.path.join(dummy_dir, "charconv")
with open(charconv_path, "w", encoding="utf-8") as f:
    f.write("""#ifndef DUMMY_CHARCONV_H
#define DUMMY_CHARCONV_H

#include_next <charconv>
#include <cstdio>
#include <system_error>

namespace std {
    inline to_chars_result to_chars(char* first, char* last, double value) {
        int len = std::snprintf(first, last - first, "%.17g", value);
        if (len < 0 || len >= (last - first)) {
            return {last, std::errc::value_too_large};
        }
        return {first + len, std::errc{}};
    }

    inline to_chars_result to_chars(char* first, char* last, float value) {
        int len = std::snprintf(first, last - first, "%.9g", value);
        if (len < 0 || len >= (last - first)) {
            return {last, std::errc::value_too_large};
        }
        return {first + len, std::errc{}};
    }
}

#endif
""")

print("Generated dummy header mocks (<concepts>, <span>, <bit>, <memory>, <charconv>).")

# 2. Gather include directories
include_dirs = [
    dummy_dir,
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

# Gather source files to compile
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
    "vendor/core/src/core/unicode",
]

source_files = ["run_benchmarks.cpp"]

# Exclude platform/utility files that rely on OS stacktrace, process spawning, or temp files
excluded_files = {"spawn.cc", "stacktrace.cc"}

for sdir in source_dirs:
    if not os.path.exists(sdir):
        continue
    for file in os.listdir(sdir):
        if file.endswith(".cc"):
            if file.endswith(".in.cc"):
                continue
            if file in excluded_files:
                continue
            if sdir == "src/test" or file.startswith("test_") or file.endswith("_test.cc"):
                continue
            source_files.append(os.path.join(sdir, file))

# MinGW G++ compiler path
gpp_path = r"C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\bin\g++.exe"

# Construct compilation command
cmd = [gpp_path, "-std=c++2a", "-fconcepts", "-O3", "-Wall", "-DNOMINMAX", "-o", "run_benchmarks.exe"]

# Add include options
for idir in include_dirs:
    cmd.append(f"-I{idir}")

# Add source files
cmd.extend(source_files)

print(f"Compiling {len(source_files)} source files using MinGW g++...")
print("Running command: " + " ".join(cmd))

# Run g++ compiler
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
