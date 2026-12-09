// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReflectableBulletThrown.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ReflectableBulletThrown::loadParams_() {
    botw::abi::call<void>(0x02857f58u, this); // uking::ai::ReflectableThrown::loadParams_
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mTargetDir_d, "TargetDir");
    getStaticParam(&mReclectSpd_s, "ReclectSpd");
}

bool ReflectableBulletThrown::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02857900u, this, heap);
}

void ReflectableBulletThrown::leave_() { botw::abi::call<void>(0x02857f48u, this); }

bool ReflectableBulletThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6d8u, 0x1048d6dcu, 0x10146d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d6d0u, 0x1048d6d4u, 0x10146d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10146cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10146ce0u>>(type);
}

BOTW_EXPORT(0x028550c0, &ReflectableBulletThrown::loadParams_);

BOTW_EXPORT(0x0285505c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02857880u>);
BOTW_EXPORT(0x028550b0, &ReflectableBulletThrown::init_);
BOTW_EXPORT(0x028550bc, &ReflectableBulletThrown::leave_);
BOTW_EXPORT(0x02855c68, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02855d64, &ReflectableBulletThrown::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
