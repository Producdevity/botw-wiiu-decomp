// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgChargeArrow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkASTrgChargeArrow::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsEndState_s, "IsEndState");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

bool ForkASTrgChargeArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888acu, 0x104888b0u, 0x1004d334u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004d324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004d314u>>(type);
}

void ForkASTrgChargeArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
}

BOTW_EXPORT(0x021ec318, &ForkASTrgChargeArrow::enter_);
BOTW_EXPORT(0x021ec2bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ec528, &ForkASTrgChargeArrow::loadParams_);
BOTW_EXPORT(0x021ec6d0, &ForkASTrgChargeArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
