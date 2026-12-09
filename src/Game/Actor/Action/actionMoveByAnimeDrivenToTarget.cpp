// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDrivenToTarget.h"

namespace uking::action {

void MoveByAnimeDrivenToTarget::loadParams_() {
    botw::abi::call<void>(0x022fac6cu, this); // base::loadParams_
    getStaticParam(&mAnimRotateMax_s, "AnimRotateMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x022fc16c, &MoveByAnimeDrivenToTarget::loadParams_);

} // namespace uking::action
