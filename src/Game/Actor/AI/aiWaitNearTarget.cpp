// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaitNearTarget.h"

namespace uking::ai {

bool WaitNearTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba2cu, 0x1048ba28u, 0x1016f4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016f4d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016f4c4u>>(type);
}

bool WaitNearTarget::init_(sead::Heap* heap) { return true; }

void WaitNearTarget::leave_() {}

void WaitNearTarget::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mStartCloseDistOffset_s, "StartCloseDistOffset");
    getStaticParam(&mOutDistOffset_s, "OutDistOffset");
    getStaticParam(&mIsCheckLineReachableForClose_s, "IsCheckLineReachableForClose");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x029670bc, &WaitNearTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02966288, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029662dc, &WaitNearTarget::init_);
BOTW_EXPORT(0x02966938, &WaitNearTarget::leave_);
BOTW_EXPORT(0x0296693c, &WaitNearTarget::loadParams_);

} // namespace uking::ai
