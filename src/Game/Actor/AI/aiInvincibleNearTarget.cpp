// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInvincibleNearTarget.h"

namespace uking::ai {

void InvincibleNearTarget::loadParams_() {
    botw::abi::call<void>(0x026d6fbcu, this); // uking::ai::InvincibleNearTargetBase::loadParams_
    getStaticParam(&mGuardEndTime_s, "GuardEndTime");
    getStaticParam(&mGuardStartAngle_s, "GuardStartAngle");
    getStaticParam(&mGuardEndAngle_s, "GuardEndAngle");
}

BOTW_EXPORT(0x026d5ddc, &InvincibleNearTarget::loadParams_);

} // namespace uking::ai
