// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNeckOnlyRotateDynPosBasic.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkNeckOnlyRotateDynPosBasic::loadParams_() { getDynamicParam(&mTargetPos_d, "TargetPos"); }

bool ForkNeckOnlyRotateDynPosBasic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c60u, 0x10488c64u, 0x100564a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056488u>>(type);
}

BOTW_EXPORT(0x022147d0, &constructAction<ForkNeckOnlyRotateDynPosBasic, 0x100564ccu>);
BOTW_EXPORT(0x0221483c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022148bc, &ForkNeckOnlyRotateDynPosBasic::loadParams_);
BOTW_EXPORT(0x02214cec, &ForkNeckOnlyRotateDynPosBasic::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
