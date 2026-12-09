// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelThreeBreathAttack.h"

namespace uking::ai {

bool LynelThreeBreathAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb84u, 0x1048cb80u, 0x1012470cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101246fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101246ecu>>(type);
}

bool LynelThreeBreathAttack::init_(sead::Heap* heap) { return true; }

void LynelThreeBreathAttack::leave_() {}

void LynelThreeBreathAttack::loadParams_() {
    getStaticParam(&mNearRange_s, "NearRange");
    getStaticParam(&mFarRange_s, "FarRange");
    getStaticParam(&mIsCheckXZ_s, "IsCheckXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02755b50, &LynelThreeBreathAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027548dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02754930, &LynelThreeBreathAttack::init_);
BOTW_EXPORT(0x027550d8, &LynelThreeBreathAttack::leave_);
BOTW_EXPORT(0x027550dc, &LynelThreeBreathAttack::loadParams_);

} // namespace uking::ai
