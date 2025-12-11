#include "ThreadPool.h"
#include <iostream>

ThreadPool::ThreadPool(size_t worker_count) {
    for (size_t i = 0; i < worker_count; ++i) {
        workers.emplace_back([this]{ this->worker_loop(); });
    }
}

ThreadPool::~ThreadPool() {
    shutdown();
}

void ThreadPool::submit(std::function<void()> job) {
    if (!accepting.load()) return;
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        task_queue.emplace_back(std::move(job));
    }
    cv.notify_one();
}

void ThreadPool::shutdown() {
    bool expected = true;
    if (!accepting.compare_exchange_strong(expected, false)) {
        // already shutting down
    }
    cv.notify_all();
    for (auto &t : workers) {
        if (t.joinable()) t.join();
    }
    stopped.store(true);
}

void ThreadPool::shutdown_now() {
    accepting.store(false);
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        task_queue.clear();
    }
    cv.notify_all();
    for (auto &t : workers) {
        if (t.joinable()) t.join();
    }
    stopped.store(true);
}

void ThreadPool::worker_loop() {
    while (accepting.load() || !task_queue.empty()) {
        std::function<void()> job;
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            cv.wait(lock, [this]{ return !accepting.load() || !task_queue.empty(); });
            if (!task_queue.empty()) {
                job = std::move(task_queue.front());
                task_queue.pop_front();
            } else {
                continue;
            }
        }
        try {
            job();
            executed_count.fetch_add(1);
        } catch (const std::exception &e) {
            std::cerr << "Task threw exception: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "Task threw unknown exception" << std::endl;
        }
    }
}

size_t ThreadPool::get_worker_count() const { return workers.size(); }
uint64_t ThreadPool::tasks_executed() const { return executed_count.load(); }
