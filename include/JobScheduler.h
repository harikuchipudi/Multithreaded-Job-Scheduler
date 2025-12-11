#pragma once
#include <functional>
#include <chrono>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <cstdint>
#include <memory>
#include "ThreadPool.h"

enum class JobPriority { HIGH = 0, MEDIUM = 1, LOW = 2 };

struct Job {
    uint64_t id;
    JobPriority priority;
    std::chrono::steady_clock::time_point execute_at; // for delays
    std::function<void()> task;

    Job(uint64_t id_, JobPriority p, std::chrono::steady_clock::time_point t, std::function<void()> f)
        : id(id_), priority(p), execute_at(t), task(std::move(f)) {}
};

struct JobComparator {
    bool operator()(const Job& a, const Job& b) const {
        if (a.execute_at != b.execute_at) return a.execute_at > b.execute_at;
        return static_cast<int>(a.priority) > static_cast<int>(b.priority);
    }
};

class JobScheduler {
public:
    explicit JobScheduler(size_t worker_count = std::thread::hardware_concurrency());
    ~JobScheduler();

    // Submit job with optional delay in milliseconds and priority
    uint64_t submit(std::function<void()> job, uint64_t delay_ms = 0, JobPriority priority = JobPriority::MEDIUM);

    // Graceful shutdown, waits for queued and running jobs
    void shutdown();

    // Force shutdown: clears pending jobs
    void shutdown_now();

    // Metrics
    uint64_t total_submitted() const;
    uint64_t total_executed() const;
    size_t pending_jobs() const;

private:
    void dispatcher_loop();

    ThreadPool pool;
    std::priority_queue<Job, std::vector<Job>, JobComparator> pq;
    mutable std::mutex pq_mutex;
    std::condition_variable pq_cv;
    std::thread dispatcher;
    std::atomic<uint64_t> job_counter{0};
    std::atomic<uint64_t> submitted{0};
    std::atomic<uint64_t> executed{0};
    std::atomic<bool> accepting{true};
    std::atomic<bool> stopped{false};
};
