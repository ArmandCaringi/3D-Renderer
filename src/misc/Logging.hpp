#ifndef LOGGING_HPP
#define LOGGING_HPP

#include <iostream>
#include <utility>
#include <chrono>
#include <format>

namespace Logging {
    enum class LogType : char {
        Untyped,
        Info,
        Warning,
        Error,
        Fatal
    };

    char logBitMap = 0;
    
    void enableLogging() {
        logBitMap = ~0;
    }

    void enableLogging(LogType type) {
        logBitMap |= 1 << static_cast<char>(type);
    }

    void disableLogging() {
        logBitMap = 0;
    }

    void disableLogging(LogType type) {
        logBitMap &= ~(1 << static_cast<char>(type));
    }

    template <typename... Args>
    void logWithType(LogType type, const bool timestamped, Args... args) {
        if (!(logBitMap & (1 << static_cast<char>(type)))) return;
        if (timestamped) {
            const auto now = std::chrono::system_clock::now();
            std::cout << std::format("{:%H:%M:%S}: ", now);
        }
        switch (type) {
            case (LogType::Info):
                std::cout << "INFO: ";
                break;
            case (LogType::Warning):
                std::cout << "WARN: ";
                break;
            case (LogType::Error):
                std::cout << "ERROR: ";
                break;
            case (LogType::Fatal):
                std::cout << "FATAL: ";
                break;
            default:
                break;
        }
        (std::cout << ... << args) << std::endl;
    }
    
    template <typename... Args>
    void info(const bool timestamped, Args... args) {
        logWithType(LogType::Info, timestamped, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void warn(const bool timestamped, Args... args) {
        logWithType(LogType::Warning, timestamped, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void error(const bool timestamped, Args... args) {
        logWithType(LogType::Error, timestamped, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void fatal(const bool timestamped, Args... args) {
        logWithType(LogType::Fatal, timestamped, std::forward<Args>(args)...);
    }

    template <typename... Args>
    void log(const bool timestamped, Args... args) {
        logWithType(LogType::Untyped, timestamped, std::forward<Args>(args)...);
    }
}


#endif