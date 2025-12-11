# High-Performance Multithreaded Job Scheduler (C++)

**Overview**  
A production-style job scheduler demonstrating a thread pool, priority scheduling, delayed execution, graceful shutdown, and runtime metrics. Built with modern C++17 and a small, clear codebase suitable for interview walkthroughs.

**Features**

- Fixed-size Thread Pool with worker threads
- Priority + delayed jobs (use `execute_at` for scheduling)
- Graceful shutdown and force-shutdown paths
- Atomic metrics: submitted & executed counts
- Simple, extensible architecture (clear header/source separation)
- Example usage in `examples/example_main.cpp`

**Why add this to your resume?**  
This project showcases multithreading (std::thread, mutexes, condition variables), concurrency design, careful handling of timing and scheduling, and engineering tradeoffs — exactly the topics interviewers probe for C++ systems/backend roles.

## Build & Run

Requirements: CMake (>=3.10), a C++17-capable compiler (g++/clang)

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
./example
```

## Files

- `include/ThreadPool.h`, `src/ThreadPool.cpp` — simple thread pool implementation
- `include/JobScheduler.h`, `src/JobScheduler.cpp` — priority + delayed job dispatcher
- `examples/example_main.cpp` — demo program
- `CMakeLists.txt` — build config

<!--## Extensions & Interview Upsells (things you can implement next)-->
<!--- Work-stealing thread pool-->
<!--- Lock-free task queue (using atomics)-->
<!--- Task cancellation & futures-->
<!--- Performance benchmarks & microbenchmarks-->
<!--- Integration tests and CI (GitHub Actions)-->

## License
MIT
