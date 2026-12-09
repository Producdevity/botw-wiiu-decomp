// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyLookAtTarget.h"

namespace uking::ai {

bool PreyLookAtTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0c4u, 0x1048d0c0u, 0x10138a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10138a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10138a00u>>(type);
}

bool PreyLookAtTarget::init_(sead::Heap* heap) { return true; }

void PreyLookAtTarget::loadParams_() {
    getStaticParam(&mLimitAngle_s, "LimitAngle");
    getStaticParam(&mIsUpdateViewPos_s, "IsUpdateViewPos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x027f0430, &PreyLookAtTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ef394, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ef3e8, &PreyLookAtTarget::init_);
BOTW_EXPORT(0x027efd10, &PreyLookAtTarget::loadParams_);

} // namespace uking::ai
