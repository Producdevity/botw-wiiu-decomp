// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelSpinAttack.h"

namespace uking::action {

void LynelSpinAttack::loadParams_() {
    botw::abi::call<void>(0x02228684u, this); // base::loadParams_
    getStaticParam(&mMinLoopTime_s, "MinLoopTime");
    getStaticParam(&mLoopEndAngle_s, "LoopEndAngle");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mLoopASName_s, "LoopASName");
    getStaticParam(&mEndASName_s, "EndASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x022ef190, &LynelSpinAttack::loadParams_);

} // namespace uking::action
