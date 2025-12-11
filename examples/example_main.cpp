#include <iostream>
#include <chrono>
#include <thread>
#include "JobScheduler.h"

int main() {
    JobScheduler scheduler(std::thread::hardware_concurrency() > 0 ? std::thread::hardware_concurrency() : 4);

    // submit immediate jobs
    for (int i = 0; i < 8; ++i) {
        scheduler.submit([i](){
            std::cout << "Immediate job " << i << " running on thread " << std::this_thread::get_id() << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }, 0, JobPriority::MEDIUM);
    }

    // submit delayed high priority job
    scheduler.submit([](){
        std::cout << "High priority delayed job executed" << std::endl;
    }, 500, JobPriority::HIGH);

    // submit low priority but immediate jobs
    for (int i = 0; i < 4; ++i) {
        scheduler.submit([i](){
            std::cout << "Low job " << i << " running" << std::endl;
        }, 0, JobPriority::LOW);
    }

    // submit periodic-like jobs by scheduling next within task (demo)
    scheduler.submit([&scheduler](){
        static int cnt = 0;
        std::cout << "Periodic style job run " << ++cnt << std::endl;
        if (cnt < 3) {
            scheduler.submit([](){ std::cout << "Followup job" << std::endl; }, 300, JobPriority::MEDIUM);
        }
    }, 200, JobPriority::MEDIUM);

    std::this_thread::sleep_for(std::chrono::seconds(3));
    std::cout << "Submitted: " << scheduler.total_submitted() << " Executed: " << scheduler.total_executed() << " Pending: " << scheduler.pending_jobs() << std::endl;

    scheduler.shutdown();
    std::cout << "Scheduler stopped. Final Executed: " << scheduler.total_executed() << std::endl;
    return 0;
}
