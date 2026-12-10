// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgGolemChemicalReset.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkASTrgGolemChemicalReset::loadParams_() {
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

bool ForkASTrgGolemChemicalReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048891cu, 0x10488920u, 0x1004dea4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004de94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004de84u>>(type);
}

void ForkASTrgGolemChemicalReset::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021ee608, &ForkASTrgGolemChemicalReset::enter_);
BOTW_EXPORT(0x021ee540, &constructAction<ForkASTrgGolemChemicalReset, 0x1004dee4u>);
BOTW_EXPORT(0x021ee5ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ee714, &ForkASTrgGolemChemicalReset::loadParams_);
BOTW_EXPORT(0x021ee848, &ForkASTrgGolemChemicalReset::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
