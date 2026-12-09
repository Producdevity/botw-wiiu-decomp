// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddSwarmMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool AddSwarmMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b18cu, 0x1048b190u, 0x100c7738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7718u>>(type);
}

bool AddSwarmMove::init_(sead::Heap* heap) { return true; }

void AddSwarmMove::leave_() {}

void AddSwarmMove::loadParams_() {
    getStaticParam(&mIgnoreSensorTime_s, "IgnoreSensorTime");
    getStaticParam(&mSubSpeed_s, "SubSpeed");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mIsEndBySensor_s, "IsEndBySensor");
    getStaticParam(&mAnimName_s, "AnimName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AddSwarmMove::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x024c2bc0, &AddSwarmMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c1f20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c1f74, &AddSwarmMove::init_);
BOTW_EXPORT(0x024c2414, &AddSwarmMove::leave_);
BOTW_EXPORT(0x024c2418, &AddSwarmMove::loadParams_);

BOTW_EXPORT(0x024c2c7c, &AddSwarmMove::isFinished);

} // namespace uking::ai
