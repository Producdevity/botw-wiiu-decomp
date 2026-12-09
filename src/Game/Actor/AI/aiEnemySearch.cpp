// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySearch.h"

namespace uking::ai {

void EnemySearch::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchDist_s, "SearchDist");
    getStaticParam(&mSearchAng_s, "SearchAng");
    getStaticParam(&mIsUseSight_s, "IsUseSight");
    getStaticParam(&mLineReachableWeaponDist_s, "LineReachableWeaponDist");
}

BOTW_EXPORT(0x025ebd64, &EnemySearch::loadParams_);

} // namespace uking::ai
