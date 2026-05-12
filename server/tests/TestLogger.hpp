#pragma once
#include <mutex>
#include <cstdio>
#include <cstdarg>

struct TestLogger {
    inline static std::mutex mtx;

    static void log(const char* fmt, ...) {
        std::lock_guard<std::mutex> lock(mtx);
        va_list args;
        va_start(args, fmt);
        vprintf(fmt, args);
        va_end(args);
        fflush(stdout);
    }
};

#define TLOG(...) TestLogger::log(__VA_ARGS__)
