#pragma once
#include <chrono>
#include <string>

// High-resolution timer wrapper using std::chrono
class Timer {
public:
    Timer() : running_(false), elapsed_(0.0) {}

    void start() {
        start_ = std::chrono::high_resolution_clock::now();
        running_ = true;
    }

    void stop() {
        if (running_) {
            auto end = std::chrono::high_resolution_clock::now();
            elapsed_ += std::chrono::duration<double, std::milli>(end - start_).count();
            running_ = false;
        }
    }

    void reset() {
        elapsed_ = 0.0;
        running_ = false;
    }

    // Elapsed time in milliseconds
    double elapsedMs() const {
        if (running_) {
            auto now = std::chrono::high_resolution_clock::now();
            return elapsed_ + std::chrono::duration<double, std::milli>(now - start_).count();
        }
        return elapsed_;
    }

    // Elapsed time in microseconds
    double elapsedUs() const {
        return elapsedMs() * 1000.0;
    }

    // Elapsed time in seconds
    double elapsedSec() const {
        return elapsedMs() / 1000.0;
    }

    // Format elapsed time as string
    std::string format() const {
        double ms = elapsedMs();
        if (ms < 1.0) {
            return std::to_string(ms * 1000.0).substr(0, 6) + " us";
        } else if (ms < 1000.0) {
            return std::to_string(ms).substr(0, 7) + " ms";
        } else {
            return std::to_string(ms / 1000.0).substr(0, 6) + " s";
        }
    }

    bool isRunning() const { return running_; }

private:
    std::chrono::high_resolution_clock::time_point start_;
    bool running_;
    double elapsed_;  // accumulated milliseconds
};
