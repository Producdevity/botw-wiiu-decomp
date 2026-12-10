// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInvincibleNearTargetBase.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void InvincibleNearTargetBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mGuardStartDist_s, "GuardStartDist");
    getStaticParam(&mGuardEndDist_s, "GuardEndDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool InvincibleNearTargetBase::init_(sead::Heap* heap) { return true; }

void InvincibleNearTargetBase::leave_() { vcallSelf<void, 0x12cu>(this, false); }

bool InvincibleNearTargetBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c700u, 0x1048c704u, 0x101145bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114574u>>(type);
}

BOTW_EXPORT(0x026d6fa8, &InvincibleNearTargetBase::leave_);
BOTW_EXPORT(0x026d6fbc, &InvincibleNearTargetBase::loadParams_);

BOTW_EXPORT(0x026d6688, &InvincibleNearTargetBase::init_);
BOTW_EXPORT(0x026d7958, &InvincibleNearTargetBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
