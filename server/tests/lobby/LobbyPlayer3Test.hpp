#pragma once
#include <atomic>
#include "MatchManager.hpp"

void runPlayer3LobbySequence(std::atomic<int>& sharedMatchID, MatchManager* mm);
