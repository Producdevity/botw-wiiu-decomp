// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkJumpToTargetOnDownEnd.h"

namespace uking::action {

bool ForkJumpToTargetOnDownEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bdcu, 0x10488bd8u, 0x10054f78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054f68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054f58u>>(type);
}

bool ForkJumpToTargetOnDownEnd::init_(sead::Heap* heap) { return true; }

void ForkJumpToTargetOnDownEnd::leave_() {}

void ForkJumpToTargetOnDownEnd::loadParams_() {
    getStaticParam(&mAngleDir_s, "AngleDir");
    getStaticParam(&mJumpDist_s, "JumpDist");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mLimitSpeed_s, "LimitSpeed");
    getStaticParam(&mEndGrSpeed_s, "EndGrSpeed");
    getStaticParam(&mJumpMinDist_s, "JumpMinDist");
    getStaticParam(&mOnGround_s, "OnGround");
    getStaticParam(&mIsBasisByTarget_s, "IsBasisByTarget");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0220ffd0, &ForkJumpToTargetOnDownEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220f3e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220f434, &ForkJumpToTargetOnDownEnd::init_);
BOTW_EXPORT(0x0220fa80, &ForkJumpToTargetOnDownEnd::leave_);
BOTW_EXPORT(0x0220fa84, &ForkJumpToTargetOnDownEnd::loadParams_);

} // namespace uking::action
