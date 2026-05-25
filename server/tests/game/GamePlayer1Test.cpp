#include "GamePlayer1Test.hpp"

#include <UnitTest++/UnitTest++.h>

void runPlayer1GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    (void)sharedMatchID;
    (void)mm;

    // Fonction conservée pour compatibilité avec l'ancien découpage des tests.
    // La simulation complète est maintenant orchestrée directement dans ThreadedGameTests.cpp.
    CHECK(true);
}
