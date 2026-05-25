#ifndef GAME_PLAYER_2_TEST_HPP
#define GAME_PLAYER_2_TEST_HPP

#include <atomic>

class MatchManager;

void runPlayer2GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm);

#endif
