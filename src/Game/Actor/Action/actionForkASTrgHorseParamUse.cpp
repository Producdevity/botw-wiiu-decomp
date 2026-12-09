// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgHorseParamUse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgHorseParamUse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488924u, 0x10488928u, 0x1004e004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004dff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004dfe4u>>(type);
}

BOTW_EXPORT(0x021ee904, &constructAction<ForkASTrgHorseParamUse, 0x1004e068u>);
BOTW_EXPORT(0x021ee968, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021eed54, &ForkASTrgHorseParamUse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
