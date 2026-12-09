// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkChemicalChuchuAttack.h"

namespace uking::action {

void ForkChemicalChuchuAttack::loadParams_() {
    botw::abi::call<void>(0x02216ff0u,
                          this); // uking::action::ForkNoWeaponAttackAllTime::loadParams_
    getStaticParam(&mLandAtkTime_s, "LandAtkTime");
    getStaticParam(&mLandAtkRadius_s, "LandAtkRadius");
}

BOTW_EXPORT(0x021f9b5c, &ForkChemicalChuchuAttack::loadParams_);

} // namespace uking::action
