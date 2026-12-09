// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgRemainsHowl.h"

namespace uking::action {

void ForkASTrgRemainsHowl::loadParams_() {
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getDynamicParam(&mIsTargetLost_d, "IsTargetLost");
}

bool ForkASTrgRemainsHowl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488934u, 0x10488930u, 0x1004e188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004e178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004e168u>>(type);
}

BOTW_EXPORT(0x021eeec4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f0164, &ForkASTrgRemainsHowl::loadParams_);
BOTW_EXPORT(0x021f07e0, &ForkASTrgRemainsHowl::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
