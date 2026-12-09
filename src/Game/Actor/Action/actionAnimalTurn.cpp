// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalTurn.h"

namespace uking::action {

void AnimalTurn::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mAnimPlayRate_s, "AnimPlayRate");
    getStaticParam(&mFinishAngleRange_s, "FinishAngleRange");
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x020c9ba4, &AnimalTurn::loadParams_);

} // namespace uking::action
