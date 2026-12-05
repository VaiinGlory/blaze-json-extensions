#include <sourcemeta/blaze/compiler.h>
#include <sourcemeta/blaze/evaluator.h>
#include <sourcemeta/blaze/evaluator_thread_pool.h>
#include <sourcemeta/blaze/foundation.h>
#include <sourcemeta/core/io.h>
#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonl.h>

#include <algorithm>
#include <chrono>
#include <fstream>
#include <future>
#include <iostream>
#include <thread>
#include <vector>

int main(int argc, char **argv) {
  if (argc < 3) {
    std::cerr << "Usage: " << argv[0] << " <schema.json> <instances.jsonl>\n";
    return 1;
  }

  const auto schema = sourcemeta::core::read_json(argv[1]);
  const auto tmpl =
      sourcemeta::blaze::compile(schema, sourcemeta::blaze::schema_walker,
                                 sourcemeta::blaze::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 sourcemeta::blaze::Mode::FastValidation);

  std::cout << "Template: track=" << tmpl.track << " dynamic=" << tmpl.dynamic
            << "\n";

  // Dump compiled template JSON for inspection (best-effort)
  try {
    const auto tmpl_json = sourcemeta::blaze::to_json(tmpl);
    std::ofstream tmpf("/tmp/template.json");
    if (tmpf) {
      sourcemeta::core::prettify(tmpl_json, tmpf);
    }
  } catch (...) {
    // ignore failures writing template
  }

  auto stream = sourcemeta::core::read_file(argv[2]);
  std::vector<sourcemeta::core::JSON> instances;
  for (const auto &instance : sourcemeta::core::JSONL{stream}) {
    instances.push_back(instance);
  }

  const auto t0 = std::chrono::steady_clock::now();
  std::size_t count = 0;

  // Parallelize across instances using the shared EvaluatorThreadPool
  {
    const auto hw = std::thread::hardware_concurrency();
    const std::size_t workers =
        hw == 0 ? 2u : std::max<std::size_t>(1u, hw - 1);
    const std::size_t chunk = (instances.size() + workers - 1) / workers;
    std::vector<std::future<std::size_t>> futures;
    futures.reserve(workers);

    for (std::size_t w = 0; w < workers; ++w) {
      const std::size_t start = w * chunk;
      const std::size_t end = std::min(start + chunk, instances.size());
      if (start >= end) {
        break;
      }

      futures.emplace_back(
          sourcemeta::blaze::EvaluatorThreadPool::instance().submit(
              [start, end, &instances, &tmpl]() -> std::size_t {
                std::size_t processed = 0;
                sourcemeta::blaze::Evaluator local_evaluator;
                for (std::size_t i = start; i < end; ++i) {
                  local_evaluator.validate(tmpl, instances[i]);
                  ++processed;
                }
                return processed;
              }));
    }

    for (auto &f : futures) {
      try {
        count += f.get();
      } catch (...) {
        // swallow; we still count what completed
      }
    }
  }

  const auto t1 = std::chrono::steady_clock::now();
  std::chrono::duration<double> sec = t1 - t0;
  std::cout << "Processed " << count << " instances in " << sec.count()
            << "s\n";

  // Dump thread-pool instrumentation counters
  {
    auto &pool = sourcemeta::blaze::EvaluatorThreadPool::instance();
    std::cout << "ThreadPool: scheduled=" << pool.tasks_scheduled()
              << " completed=" << pool.tasks_completed()
              << " active=" << pool.active_workers()
              << " idle=" << pool.idle_workers() << "\n";
  }

  return 0;
}
