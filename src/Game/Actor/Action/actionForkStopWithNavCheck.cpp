// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStopWithNavCheck.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkStopWithNavCheck::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
}

bool ForkStopWithNavCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e04u, 0x10488e08u, 0x1005a2d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a2c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a2b0u>>(type);
}

void ForkStopWithNavCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02223a14, &ForkStopWithNavCheck::enter_);
BOTW_EXPORT(0x02223948, &constructAction<ForkStopWithNavCheck, 0x1005a308u>);
BOTW_EXPORT(0x022239b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02223ae4, &ForkStopWithNavCheck::loadParams_);
BOTW_EXPORT(0x02223c4c, &ForkStopWithNavCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
