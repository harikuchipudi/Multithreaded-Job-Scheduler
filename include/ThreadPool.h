#pragma once
#include <functional>
#include <thread>
#include <vector>
#include <queue>
#include <condition_variable>
#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <deque>

class ThreadPool {
public:
    explicit ThreadPool(size_t worker_count);
    ~ThreadPool();

    // Submit a task to run immediately
    void submit(std::function<void()> job);

    // Graceful shutdown: stop accepting jobs and wait for workers to finish
    void shutdown();

    // Force shutdown (best-effort)
    void shutdown_now();

    // Metrics
    size_t get_worker_count() const;
    uint64_t tasks_executed() const;

private:
    void worker_loop();

    std::vector<std::thread> workers;
    std::deque<std::function<void()>> task_queue;
    std::mutex queue_mutex;
    std::condition_variable cv;
    std::atomic<bool> accepting{true};
    std::atomic<bool> stopped{false};
    std::atomic<uint64_t> executed_count{0};
};
