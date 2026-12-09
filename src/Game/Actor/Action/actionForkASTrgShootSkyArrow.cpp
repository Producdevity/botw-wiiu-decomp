// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgShootSkyArrow.h"

namespace uking::action {

void ForkASTrgShootSkyArrow::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mBaseBoneName_s, "BaseBoneName");
    getStaticParam(&mFrontDirOfBaseBone_s, "FrontDirOfBaseBone");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool ForkASTrgShootSkyArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048895cu, 0x10488958u, 0x1004e800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004e7f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004e7e0u>>(type);
}

BOTW_EXPORT(0x021f2510, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f2a9c, &ForkASTrgShootSkyArrow::loadParams_);
BOTW_EXPORT(0x021f313c, &ForkASTrgShootSkyArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
