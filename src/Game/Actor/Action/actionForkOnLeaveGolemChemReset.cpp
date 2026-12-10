// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOnLeaveGolemChemReset.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkOnLeaveGolemChemReset::loadParams_() {
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

bool ForkOnLeaveGolemChemReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d08u, 0x10488d0cu, 0x10057d0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057cfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057cecu>>(type);
}

void ForkOnLeaveGolemChemReset::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02219f38, &ForkOnLeaveGolemChemReset::enter_);
BOTW_EXPORT(0x02219e70, &constructAction<ForkOnLeaveGolemChemReset, 0x10057d4cu>);
BOTW_EXPORT(0x02219edc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221a020, &ForkOnLeaveGolemChemReset::loadParams_);
BOTW_EXPORT(0x0221a140, &ForkOnLeaveGolemChemReset::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
