// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetInFanAreaSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TargetInFanAreaSelect::loadParams_() {
    botw::abi::call<void>(0x02922440u, this); // base::loadParams_
    getStaticParam(&mNearYMax_s, "NearYMax");
    getStaticParam(&mNearYMin_s, "NearYMin");
    getStaticParam(&mFarYMax_s, "FarYMax");
    getStaticParam(&mFarYMin_s, "FarYMin");
    getStaticParam(&mXZRange_s, "XZRange");
    getStaticParam(&mAngle_s, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TargetInFanAreaSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x029220a0u, this, heap);
}

void TargetInFanAreaSelect::leave_() { botw::abi::call<void>(0x0292243cu, this); }

bool TargetInFanAreaSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048deb8u, 0x1048deb4u, 0x10166848u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4e0u, 0x1048b4e4u, 0x10166838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10166828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10166818u>>(type);
}

bool TargetInFanAreaSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TargetInFanAreaSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02922820, &TargetInFanAreaSelect::loadParams_);

BOTW_EXPORT(0x029227bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0292204cu>);
BOTW_EXPORT(0x02922810, &TargetInFanAreaSelect::init_);
BOTW_EXPORT(0x0292281c, &TargetInFanAreaSelect::leave_);
BOTW_EXPORT(0x02922f48, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02922f90, &TargetInFanAreaSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0292308c, &TargetInFanAreaSelect::isFinished);
BOTW_EXPORT(0x029230f0, &TargetInFanAreaSelect::isFailed);

} // namespace uking::ai
