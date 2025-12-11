#include "JobScheduler.h"
#include <iostream>
#include <thread>

JobScheduler::JobScheduler(size_t worker_count) : pool(worker_count) {
    dispatcher = std::thread([this]{ this->dispatcher_loop(); });
}

JobScheduler::~JobScheduler() {
    shutdown();
}

uint64_t JobScheduler::submit(std::function<void()> job, uint64_t delay_ms, JobPriority priority) {
    if (!accepting.load()) return 0;
    uint64_t id = ++job_counter;
    auto when = std::chrono::steady_clock::now() + std::chrono::milliseconds(delay_ms);
    Job j(id, priority, when, std::move(job));
    {
        std::lock_guard<std::mutex> lock(pq_mutex);
        pq.push(std::move(j));
        submitted.fetch_add(1);
    }
    pq_cv.notify_one();
    return id;
}

void JobScheduler::dispatcher_loop() {
    while (accepting.load() || !pq.empty()) {
        std::unique_lock<std::mutex> lock(pq_mutex);
        if (pq.empty()) {
            pq_cv.wait(lock, [this]{ return !accepting.load() || !pq.empty(); });
        } else {
            auto now = std::chrono::steady_clock::now();
            auto top = pq.top();
            if (top.execute_at <= now) {
                Job job = top;
                pq.pop();
                lock.unlock();
                pool.submit([this, job](){
                    try {
                        job.task();
                    } catch (...) {
                        std::cerr << "Job " << job.id << " threw exception" << std::endl;
                    }
                    executed.fetch_add(1);
                });
            } else {
                pq_cv.wait_until(lock, top.execute_at);
            }
        }
    }
    stopped.store(true);
}

void JobScheduler::shutdown() {
    bool expected = true;
    if (!accepting.compare_exchange_strong(expected, false)) {
        // already shutting down
    }
    pq_cv.notify_all();
    if (dispatcher.joinable()) dispatcher.join();
    pool.shutdown();
}

void JobScheduler::shutdown_now() {
    accepting.store(false);
    {
        std::lock_guard<std::mutex> lock(pq_mutex);
        while(!pq.empty()) pq.pop();
    }
    pq_cv.notify_all();
    if (dispatcher.joinable()) dispatcher.join();
    pool.shutdown_now();
}

uint64_t JobScheduler::total_submitted() const { return submitted.load(); }
uint64_t JobScheduler::total_executed() const { return executed.load(); }
size_t JobScheduler::pending_jobs() const {
    std::lock_guard<std::mutex> lock(pq_mutex);
    return pq.size();
}
