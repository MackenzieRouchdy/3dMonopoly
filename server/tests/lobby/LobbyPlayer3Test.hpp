#pragma once
#include "MatchManager.hpp"
#include <atomic>
void runPlayer3LobbySequence(std::atomic<int>& sharedMatchID, MatchManager* mm);
