// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgShootArrowWithBaseBone.h"

namespace uking::action {

void ForkASTrgShootArrowWithBaseBone::loadParams_() {
    botw::abi::call<void>(0x021f1258u, this); // uking::action::ForkASTrgShootArrow::loadParams_
    getStaticParam(&mFrontDirAngle_s, "FrontDirAngle");
    getStaticParam(&mIsAddTargetActorAimPosHeight_s, "IsAddTargetActorAimPosHeight");
    getStaticParam(&mBaseBoneName_s, "BaseBoneName");
    getStaticParam(&mFrontDirOfBaseBone_s, "FrontDirOfBaseBone");
}

bool ForkASTrgShootArrowWithBaseBone::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488954u, 0x10488950u, 0x1004e65cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048894cu, 0x10488948u, 0x1004e64cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004e63cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004e62cu>>(type);
}

BOTW_EXPORT(0x021f1c4c, &ForkASTrgShootArrowWithBaseBone::loadParams_);

BOTW_EXPORT(0x021f1be8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021f09f8u>);
BOTW_EXPORT(0x021f2344, &ForkASTrgShootArrowWithBaseBone::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
