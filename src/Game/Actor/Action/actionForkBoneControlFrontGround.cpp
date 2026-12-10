// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkBoneControlFrontGround.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkBoneControlFrontGround::loadParams_() { getStaticParam(&mTargetOffset_s, "TargetOffset"); }

bool ForkBoneControlFrontGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889b0u, 0x104889b4u, 0x1004f7c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f7b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f7a0u>>(type);
}

void ForkBoneControlFrontGround::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021f80c0, &ForkBoneControlFrontGround::enter_);
BOTW_EXPORT(0x021f7ff8, &constructAction<ForkBoneControlFrontGround, 0x1004f7f4u>);
BOTW_EXPORT(0x021f8064, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f8254, &ForkBoneControlFrontGround::loadParams_);
BOTW_EXPORT(0x021f8388, &ForkBoneControlFrontGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
