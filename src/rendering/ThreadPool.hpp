#ifndef THREAD_POOL_HPP
#define THREAD_POOL_HPP

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <exception>
#include <functional>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

#include "../misc/Logging.hpp"

// This entire section of code was made using generative AI. This choice was made to focus on learning the rendering pipeline.

class ThreadPool {
public:
    explicit ThreadPool(const std::size_t workerCount)
        : workersRemaining_(0), generation_(0), stopping_(false) {
        const std::size_t count = std::max<std::size_t>(1, workerCount);
        workers_.reserve(count);

        for (std::size_t i = 0; i < count; i++) {
            workers_.emplace_back([this]() { workerLoop(); });
        }
    }

    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stopping_ = true;
        }

        workAvailable_.notify_all();

        for (std::thread &worker : workers_) {
            worker.join();
        }
    }

    ThreadPool(const ThreadPool &) = delete;
    ThreadPool &operator=(const ThreadPool &) = delete;

    template<typename Function>
    void run(const std::size_t taskCount, Function &&function) {
        if (taskCount == 0) {
            return;
        }

        {
            std::lock_guard<std::mutex> lock(mutex_);
            task_ = std::forward<Function>(function);
            taskCount_ = taskCount;
            nextTask_.store(0, std::memory_order_relaxed);
            workersRemaining_ = workers_.size();
            workerException_ = nullptr;
            generation_++;
        }

        workAvailable_.notify_all();

        std::exception_ptr workerException;
        {
            std::unique_lock<std::mutex> lock(mutex_);
            workComplete_.wait(lock, [this]() {
                return workersRemaining_ == 0;
            });
            workerException = workerException_;
            task_ = {};
        }

        if (workerException) {
            std::rethrow_exception(workerException);
        }
    }

private:
    void workerLoop() {
        std::size_t observedGeneration = 0;

        while (true) {
            std::function<void(std::size_t)> currentTask;
            std::size_t currentTaskCount = 0;

            {
                std::unique_lock<std::mutex> lock(mutex_);
                workAvailable_.wait(lock, [this, observedGeneration]() {
                    return stopping_ || generation_ != observedGeneration;
                });

                if (stopping_) {
                    return;
                }

                observedGeneration = generation_;
                currentTask = task_;
                currentTaskCount = taskCount_;
            }

            try {
                while (true) {
                    const std::size_t taskId =
                        nextTask_.fetch_add(1, std::memory_order_relaxed);

                    if (taskId >= currentTaskCount) {
                        break;
                    }

                    currentTask(taskId);
                }
            } catch (...) {
                try {
                    throw;
                } catch (const std::exception &exception) {
                    Logging::error(false, "Worker task failed: ", exception.what());
                } catch (...) {
                    Logging::error(false, "Worker task failed");
                }
                std::lock_guard<std::mutex> lock(mutex_);
                if (!workerException_) {
                    workerException_ = std::current_exception();
                }
            }

            {
                std::lock_guard<std::mutex> lock(mutex_);
                workersRemaining_--;
                if (workersRemaining_ == 0) {
                    workComplete_.notify_one();
                }
            }
        }
    }

    std::vector<std::thread> workers_;
    std::atomic<std::size_t> nextTask_;
    std::function<void(std::size_t)> task_;
    std::size_t taskCount_ = 0;
    std::size_t workersRemaining_;
    std::size_t generation_;
    bool stopping_;
    std::exception_ptr workerException_;
    std::mutex mutex_;
    std::condition_variable workAvailable_;
    std::condition_variable workComplete_;
};

#endif
