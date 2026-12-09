// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleportBase.h"

namespace uking::action {

void TeleportBase::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEffectName_s, "EffectName");
    getStaticParam(&mIsLifeGageKeep_s, "IsLifeGageKeep");
}

bool TeleportBase::init_(sead::Heap* heap) { return true; }

bool TeleportBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x100b0910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b0900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b08f0u>>(type);
}

BOTW_EXPORT(0x02421aa8, &TeleportBase::loadParams_);

BOTW_EXPORT(0x024211a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024211f4, &TeleportBase::init_);
BOTW_EXPORT(0x0242233c, &TeleportBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
