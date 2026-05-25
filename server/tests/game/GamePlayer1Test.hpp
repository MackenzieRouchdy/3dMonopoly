#ifndef GAME_PLAYER_1_TEST_HPP
#define GAME_PLAYER_1_TEST_HPP

#include <atomic>

class MatchManager;

void runPlayer1GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm);

#endif
