// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMove.h"

namespace uking::action {

void PlayerMove::loadParams_() {
    getStaticParam(&mEnergyDash_s, "EnergyDash");
    getStaticParam(&mForceApplyPushAnm_s, "ForceApplyPushAnm");
    getStaticParam(&mEnergyDashTrig_s, "EnergyDashTrig");
    getStaticParam(&mPushContinueTime_s, "PushContinueTime");
    getStaticParam(&mPushStopDistY_s, "PushStopDistY");
    getStaticParam(&mInvalidFallFrame_s, "InvalidFallFrame");
}

bool PlayerMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffbcu, 0x1049105cu, 0x101d49e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d49d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d49b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d49a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4998u>>(type);
}

bool PlayerMove::isChangeable() const { return true; }

BOTW_EXPORT(0x02cb5f5c, &PlayerMove::loadParams_);

BOTW_EXPORT(0x02cb6314, &PlayerMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb6454, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb64a8, &PlayerMove::isChangeable);

} // namespace uking::action
