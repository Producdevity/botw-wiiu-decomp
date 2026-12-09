// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBlownOff.h"

namespace uking::action {

void BlownOff::loadParams_() {
    getStaticParam(&mAddTime_s, "AddTime");
    getStaticParam(&mLifeReflexRatio_s, "LifeReflexRatio");
    getStaticParam(&mImpulseRatio_s, "ImpulseRatio");
    botw::abi::call<void>(0x0236c0a4u, this); // uking::action::Ragdoll::loadParams_
}

BOTW_EXPORT(0x0211bf18, &BlownOff::loadParams_);

} // namespace uking::action
