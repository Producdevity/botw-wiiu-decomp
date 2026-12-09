// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimeDrivenTurn.h"

namespace uking::action {

void AnimeDrivenTurn::loadParams_() {
    getStaticParam(&mAllowChangeableFrame_s, "AllowChangeableFrame");
    getStaticParam(&mAnimPlayRate_s, "AnimPlayRate");
    getStaticParam(&mFinishAngleRange_s, "FinishAngleRange");
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsAllowAnimeDrivenNoChangeAS_s, "IsAllowAnimeDrivenNoChangeAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimeDrivenTurn::init_(sead::Heap* heap) { return true; }

void AnimeDrivenTurn::leave_() {}

bool AnimeDrivenTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d50u, 0x10486d4cu, 0x1000a710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000a700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000a6f0u>>(type);
}

BOTW_EXPORT(0x020672cc, &AnimeDrivenTurn::loadParams_);

BOTW_EXPORT(0x0206671c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02066770, &AnimeDrivenTurn::init_);
BOTW_EXPORT(0x020672c8, &AnimeDrivenTurn::leave_);
BOTW_EXPORT(0x02067838, &AnimeDrivenTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
