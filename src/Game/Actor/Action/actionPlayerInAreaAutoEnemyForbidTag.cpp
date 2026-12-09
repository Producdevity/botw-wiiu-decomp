// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerInAreaAutoEnemyForbidTag.h"

namespace uking::action {

void PlayerInAreaAutoEnemyForbidTag::loadParams_() {
    botw::abi::call<void>(0x021073a8u, this); // base::loadParams_
    getMapUnitParam(&mNonAutoPlacementAnimal_m, "NonAutoPlacementAnimal");
    getMapUnitParam(&mNonAutoPlacementBird_m, "NonAutoPlacementBird");
    getMapUnitParam(&mNonAutoPlacementEnemy_m, "NonAutoPlacementEnemy");
    getMapUnitParam(&mNonAutoPlacementFish_m, "NonAutoPlacementFish");
    getMapUnitParam(&mNonAutoPlacementInsect_m, "NonAutoPlacementInsect");
    getMapUnitParam(&mNonAutoPlacementMaterial_m, "NonAutoPlacementMaterial");
    getMapUnitParam(&mNonEnemySearchPlayer_m, "NonEnemySearchPlayer");
}

BOTW_EXPORT(0x0235db8c, &PlayerInAreaAutoEnemyForbidTag::loadParams_);

} // namespace uking::action
