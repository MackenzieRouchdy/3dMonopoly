#ifndef GAME_SYNC_HPP
#define GAME_SYNC_HPP

#include <mutex>
#include <condition_variable>

class GameSync {
private:
    std::mutex mutex_;
    std::condition_variable cv_;
    int step_;

public:
    explicit GameSync(int startStep = 1)
        : step_(startStep) {}

    void waitForStep(int expectedStep) {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&]() {
            return step_ == expectedStep;
        });
    }

    void nextStep() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            step_++;
        }
        cv_.notify_all();
    }
};

#endif
