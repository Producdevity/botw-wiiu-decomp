// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinRoot.h"

namespace uking::ai {

void AssassinRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getStaticParam(&mChangeDistance_s, "ChangeDistance");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
    getMapUnitParam(&mEquipItem3_m, "EquipItem3");
    getMapUnitParam(&mEquipItem4_m, "EquipItem4");
    getMapUnitParam(&mRideHorseName_m, "RideHorseName");
}

BOTW_EXPORT(0x02501994, &AssassinRoot::loadParams_);

} // namespace uking::ai
