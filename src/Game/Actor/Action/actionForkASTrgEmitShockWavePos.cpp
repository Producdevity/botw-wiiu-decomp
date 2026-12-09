// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgEmitShockWavePos.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgEmitShockWavePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888f4u, 0x104888f8u, 0x1004dba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888e4u, 0x104888e8u, 0x1004db90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004db80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004db70u>>(type);
}

BOTW_EXPORT(0x021edaf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022012c0u>);
BOTW_EXPORT(0x021edd54, &ForkASTrgEmitShockWavePos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021eda8c,
            &constructActionWithPad<ForkASTrgEmitShockWavePos, 0x1004dbc4u, 0x02201184u, 0x54u>);

} // namespace uking::action
