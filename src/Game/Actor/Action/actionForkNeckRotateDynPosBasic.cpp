// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNeckRotateDynPosBasic.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkNeckRotateDynPosBasic::loadParams_() {
    getStaticParam(&mUseSimpleOffset_s, "UseSimpleOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ForkNeckRotateDynPosBasic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c68u, 0x10488c6cu, 0x100565ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100565dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100565ccu>>(type);
}

BOTW_EXPORT(0x02214da8, &constructAction<ForkNeckRotateDynPosBasic, 0x10056620u>);
BOTW_EXPORT(0x02214e18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02214eb0, &ForkNeckRotateDynPosBasic::loadParams_);
BOTW_EXPORT(0x022152fc, &ForkNeckRotateDynPosBasic::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
