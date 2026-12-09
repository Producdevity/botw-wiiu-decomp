// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetPosRotFromMyPos.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TargetPosRotFromMyPos::loadParams_() {
    botw::abi::call<void>(0x02919b40u, this); // base::loadParams_
    getStaticParam(&mIsRandSign_s, "IsRandSign");
    getStaticParam(&mAngle_s, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mMinDist_s, "MinDist");
}

bool TargetPosRotFromMyPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetPosRotFromMyPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetPosRotFromMyPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df78u, 0x1048df74u, 0x10168d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10168d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168d58u>>(type);
}

BOTW_EXPORT(0x0292e98c, &TargetPosRotFromMyPos::loadParams_);

BOTW_EXPORT(0x0292e7fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x0292e850, &TargetPosRotFromMyPos::init_);
BOTW_EXPORT(0x0292e988, &TargetPosRotFromMyPos::leave_);
BOTW_EXPORT(0x0292efc0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292f080, &TargetPosRotFromMyPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
