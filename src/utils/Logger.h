#pragma once
#include <string>
#include <fstream>
#include <iostream>
#include <mutex>
#include <memory>

// Thread-safe file + console logger
class Logger {
public:
    enum Level { DEBUG, INFO, WARNING, ERROR_LEVEL };

    static Logger& instance() {
        static Logger logger;
        return logger;
    }

    void setOutputFile(const std::string& path) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (file_.is_open()) file_.close();
        file_.open(path, std::ios::out | std::ios::trunc);
        filePath_ = path;
    }

    void setLevel(Level level) { level_ = level; }
    void setConsoleOutput(bool enabled) { consoleOutput_ = enabled; }
    void setFileOutput(bool enabled) { fileOutput_ = enabled; }

    void log(Level level, const std::string& message) {
        if (level < level_) return;
        std::lock_guard<std::mutex> lock(mutex_);

        std::string prefix;
        switch (level) {
            case DEBUG:       prefix = "[DEBUG] "; break;
            case INFO:        prefix = "[INFO]  "; break;
            case WARNING:     prefix = "[WARN]  "; break;
            case ERROR_LEVEL: prefix = "[ERROR] "; break;
        }

        std::string fullMsg = prefix + message;

        if (consoleOutput_) {
            std::cout << fullMsg << std::endl;
        }
        if (fileOutput_ && file_.is_open()) {
            file_ << fullMsg << std::endl;
            file_.flush();
        }
    }

    void info(const std::string& msg)  { log(INFO, msg); }
    void debug(const std::string& msg) { log(DEBUG, msg); }
    void warn(const std::string& msg)  { log(WARNING, msg); }
    void error(const std::string& msg) { log(ERROR_LEVEL, msg); }

    // Write raw text (no prefix, no newline added by default)
    void raw(const std::string& text) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (consoleOutput_) std::cout << text;
        if (fileOutput_ && file_.is_open()) {
            file_ << text;
            file_.flush();
        }
    }

    void rawLine(const std::string& text) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (consoleOutput_) std::cout << text << std::endl;
        if (fileOutput_ && file_.is_open()) {
            file_ << text << std::endl;
            file_.flush();
        }
    }

    // Write only to file
    void fileOnly(const std::string& text) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (file_.is_open()) {
            file_ << text << std::endl;
            file_.flush();
        }
    }

    ~Logger() {
        if (file_.is_open()) file_.close();
    }

private:
    Logger() : level_(INFO), consoleOutput_(true), fileOutput_(true) {}
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::mutex mutex_;
    std::ofstream file_;
    std::string filePath_;
    Level level_;
    bool consoleOutput_;
    bool fileOutput_;
};
