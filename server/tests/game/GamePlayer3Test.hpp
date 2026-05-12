#pragma once
#include "MatchManager.hpp"
#include <atomic>
void runPlayer3GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm);
