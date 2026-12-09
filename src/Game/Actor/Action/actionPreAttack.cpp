// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPreAttack.h"

namespace uking::action {

void PreAttack::loadParams_() {
    getStaticParam(&mTurnSpd_s, "TurnSpd");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x023615d4, &PreAttack::loadParams_);

} // namespace uking::action
