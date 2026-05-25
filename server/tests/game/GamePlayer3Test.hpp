#ifndef GAME_PLAYER_3_TEST_HPP
#define GAME_PLAYER_3_TEST_HPP

#include <atomic>

class MatchManager;

void runPlayer3GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm);

#endif
