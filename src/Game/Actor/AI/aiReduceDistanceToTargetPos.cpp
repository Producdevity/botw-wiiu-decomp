// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReduceDistanceToTargetPos.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool ReduceDistanceToTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6bcu, 0x1048d6b8u, 0x10146918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10146908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101468f8u>>(type);
}

bool ReduceDistanceToTargetPos::init_(sead::Heap* heap) { return true; }

void ReduceDistanceToTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02852fa8u, this, params);
}

void ReduceDistanceToTargetPos::leave_() {}

void ReduceDistanceToTargetPos::loadParams_() {
    getStaticParam(&mDistanceScale_s, "DistanceScale");
    getStaticParam(&mMinReduceDist_s, "MinReduceDist");
    getStaticParam(&mMaxReduceDist_s, "MaxReduceDist");
    getStaticParam(&mMinDist_s, "MinDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ReduceDistanceToTargetPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ReduceDistanceToTargetPos::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x028538e4, &ReduceDistanceToTargetPos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02852e14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02852e68, &ReduceDistanceToTargetPos::init_);
BOTW_EXPORT(0x02853058, &ReduceDistanceToTargetPos::enter_);
BOTW_EXPORT(0x028531ac, &ReduceDistanceToTargetPos::leave_);
BOTW_EXPORT(0x028531b0, &ReduceDistanceToTargetPos::loadParams_);

BOTW_EXPORT(0x028539a0, &ReduceDistanceToTargetPos::isFinished);
BOTW_EXPORT(0x028539dc, &ReduceDistanceToTargetPos::isFailed);

} // namespace uking::ai
