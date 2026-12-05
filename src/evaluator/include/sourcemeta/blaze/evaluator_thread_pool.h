#ifndef SOURCEMETA_BLAZE_EVALUATOR_THREAD_POOL_H
#define SOURCEMETA_BLAZE_EVALUATOR_THREAD_POOL_H

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <queue>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace sourcemeta {
namespace blaze {

// Simple reusable thread-pool for parallel instance validation across worker
// threads. Minimal, header-only implementation with a singleton accessor.
class EvaluatorThreadPool {
public:
  EvaluatorThreadPool(const EvaluatorThreadPool &) = delete;
  EvaluatorThreadPool &operator=(const EvaluatorThreadPool &) = delete;

  static EvaluatorThreadPool &instance() {
    static EvaluatorThreadPool pool;
    return pool;
  }

  template <typename F, typename... Args>
  auto submit(F &&f, Args &&...args)
      -> std::future<std::invoke_result_t<F, Args...>> {
    using return_type = std::invoke_result_t<F, Args...>;
    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...));
    std::future<return_type> res = task->get_future();
    {
      std::unique_lock<std::mutex> lock(mutex_);
      if (stop_.load(std::memory_order_acquire))
        throw std::runtime_error("submit on stopped thread pool");
      tasks_.emplace([task]() { (*task)(); });
      tasks_scheduled_.fetch_add(1, std::memory_order_relaxed);
    }
    cv_.notify_one();
    return res;
  }

  std::uint64_t tasks_scheduled() const noexcept {
    return tasks_scheduled_.load(std::memory_order_relaxed);
  }
  std::uint64_t tasks_completed() const noexcept {
    return tasks_completed_.load(std::memory_order_relaxed);
  }
  std::uint64_t active_workers() const noexcept {
    return active_workers_.load(std::memory_order_relaxed);
  }
  std::uint64_t idle_workers() const noexcept {
    const std::uint64_t total = static_cast<std::uint64_t>(workers_.size());
    const std::uint64_t active =
        active_workers_.load(std::memory_order_relaxed);
    return total > active ? total - active : 0;
  }

  ~EvaluatorThreadPool() { stop(); }

private:
  EvaluatorThreadPool() : stop_(false) {
    const auto hw = std::thread::hardware_concurrency();
    const std::size_t count = hw == 0 ? 2u : std::max<std::size_t>(1u, hw - 1);

    for (std::size_t i = 0; i < count; ++i) {
      workers_.emplace_back([this] {
        for (;;) {
          std::function<void()> task;
          {
            std::unique_lock<std::mutex> lock(this->mutex_);
            this->cv_.wait(lock, [this] {
              return this->stop_.load(std::memory_order_acquire) ||
                     !this->tasks_.empty();
            });
            if (this->stop_.load(std::memory_order_acquire) &&
                this->tasks_.empty())
              return;
            task = std::move(this->tasks_.front());
            this->tasks_.pop();
          }
          try {
            active_workers_.fetch_add(1, std::memory_order_relaxed);
            task();
            tasks_completed_.fetch_add(1, std::memory_order_relaxed);
            active_workers_.fetch_sub(1, std::memory_order_relaxed);
          } catch (...) {
            // Swallow exceptions to keep workers alive and counters consistent
            try {
              active_workers_.fetch_sub(1, std::memory_order_relaxed);
            } catch (...) {
            }
          }
        }
      });
    }
  }

  void stop() {
    bool expected = false;
    if (!stop_.compare_exchange_strong(expected, true))
      return;
    cv_.notify_all();
    for (auto &w : workers_) {
      if (w.joinable())
        w.join();
    }
    workers_.clear();
  }

  std::vector<std::thread> workers_;
  std::queue<std::function<void()>> tasks_;
  std::mutex mutex_;
  std::condition_variable cv_;
  std::atomic<bool> stop_;

  // Instrumentation counters (lightweight)
  std::atomic<std::uint64_t> tasks_scheduled_{0};
  std::atomic<std::uint64_t> tasks_completed_{0};
  std::atomic<std::uint64_t> active_workers_{0};
};

} // namespace blaze
} // namespace sourcemeta

#endif // SOURCEMETA_BLAZE_EVALUATOR_THREAD_POOL_H
