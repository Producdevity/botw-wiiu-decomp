// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveByGuideBase.h"

namespace uking::action {

bool FreeMoveByGuideBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488eb0u, 0x10488eacu, 0x1005c338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005c328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005c318u>>(type);
}

bool FreeMoveByGuideBase::init_(sead::Heap* heap) { return true; }

void FreeMoveByGuideBase::leave_() {}

void FreeMoveByGuideBase::loadParams_() {
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getStaticParam(&mMaxAngleAcc_s, "MaxAngleAcc");
    getStaticParam(&mAngleAccRatio_s, "AngleAccRatio");
    getStaticParam(&mKeepPlacementRotation_s, "KeepPlacementRotation");
    getStaticParam(&mIsTraceRailPointRotation_s, "IsTraceRailPointRotation");
    getStaticParam(&mKeepRotationBaseBoneName_s, "KeepRotationBaseBoneName");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetFrontDir_d, "TargetFrontDir");
}

BOTW_EXPORT(0x0222ce34, &FreeMoveByGuideBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0222b71c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0222b770, &FreeMoveByGuideBase::init_);
BOTW_EXPORT(0x0222c808, &FreeMoveByGuideBase::leave_);
BOTW_EXPORT(0x0222c80c, &FreeMoveByGuideBase::loadParams_);

} // namespace uking::action
