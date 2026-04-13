#include "UtilityTile.hpp"
#include "GameState.hpp"

UtilityTile::UtilityTile(const std::string& name) : name(name) {}

int UtilityTile::getCurrentRent(GameState& game) const {
    if (ownerId == -1) return 0;

    int count = 0;
    for (auto& tile : game.getBoard()) {
        if (tile->getType() == ETileType::UTILITY) {
            if (auto ownable = std::dynamic_pointer_cast<IOwnableTile>(tile)) {
                if (ownable->getOwnerId() == ownerId) {
                    count++;
                }
            }
        }
    }

    // In Monopoly, 4x dice roll if one utility, 10x if both.
    // For now, we return a fixed value or a multiplier if we had the dice roll.
    // Let's assume a default roll of 7 for now, or just return the multiplier.
    return (count == 1) ? 4 : 10; 
}