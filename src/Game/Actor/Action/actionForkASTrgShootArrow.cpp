// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgShootArrow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkASTrgShootArrow::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsEndState_s, "IsEndState");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mOffsetRangeMin_s, "OffsetRangeMin");
    getStaticParam(&mOffsetRangeMax_s, "OffsetRangeMax");
    getStaticParam(&mOffsetRateByDist_s, "OffsetRateByDist");
    getStaticParam(&mOffsetRangeMinOutOfScreen_s, "OffsetRangeMinOutOfScreen");
    getStaticParam(&mOffsetRangeMaxOutOfScreen_s, "OffsetRangeMaxOutOfScreen");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ForkASTrgShootArrow::init_(sead::Heap* heap) { return true; }

void ForkASTrgShootArrow::leave_() {}

bool ForkASTrgShootArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048894cu, 0x10488948u, 0x1004e3f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004e3e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004e3d0u>>(type);
}

void ForkASTrgShootArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
}

BOTW_EXPORT(0x021f0a54, &ForkASTrgShootArrow::enter_);
BOTW_EXPORT(0x021f1258, &ForkASTrgShootArrow::loadParams_);

BOTW_EXPORT(0x021f09f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f0a4c, &ForkASTrgShootArrow::init_);
BOTW_EXPORT(0x021f1254, &ForkASTrgShootArrow::leave_);
BOTW_EXPORT(0x021f1a68, &ForkASTrgShootArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
