// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCurveMoveToTargetBase.h"

namespace uking::action {

void CurveMoveToTargetBase::loadParams_() {
    getStaticParam(&mMaxHeight_s, "MaxHeight");
    getStaticParam(&mTimeScale_s, "TimeScale");
    getStaticParam(&mIsDebugDrawTargetPos_s, "IsDebugDrawTargetPos");
}

bool CurveMoveToTargetBase::init_(sead::Heap* heap) { return true; }

void CurveMoveToTargetBase::leave_() {}

bool CurveMoveToTargetBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d74u, 0x10487d70u, 0x1002e380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e360u>>(type);
}

BOTW_EXPORT(0x0214e984, &CurveMoveToTargetBase::loadParams_);

BOTW_EXPORT(0x0214e3f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214e44c, &CurveMoveToTargetBase::init_);
BOTW_EXPORT(0x0214e980, &CurveMoveToTargetBase::leave_);
BOTW_EXPORT(0x0214eb44, &CurveMoveToTargetBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
