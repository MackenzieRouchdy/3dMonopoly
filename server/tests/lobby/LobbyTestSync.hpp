#pragma once
#include <atomic>

extern std::atomic<bool> p2Joined;
extern std::atomic<bool> p3Joined;
extern std::atomic<bool> p1MarkedReady;
extern std::atomic<bool> p2MarkedReady;
extern std::atomic<bool> p3MarkedReady;
extern std::atomic<bool> gameStarted;
