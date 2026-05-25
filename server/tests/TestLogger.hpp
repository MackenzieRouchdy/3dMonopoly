#ifndef TEST_LOGGER_HPP
#define TEST_LOGGER_HPP

#include <cstdio>
#include <mutex>

inline std::mutex& getTestLogMutex() {
    static std::mutex logMutex;
    return logMutex;
}

inline void TLOG(const char* fmt) {
    std::lock_guard<std::mutex> lock(getTestLogMutex());
    std::printf("%s", fmt);
    std::fflush(stdout);
}

template <typename... Args>
inline void TLOG(const char* fmt, Args... args) {
    std::lock_guard<std::mutex> lock(getTestLogMutex());
    std::printf(fmt, args...);
    std::fflush(stdout);
}

#endif
