// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirWallAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AirWallAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048732cu, 0x10487330u, 0x1001613cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001612cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001611cu>>(type);
}

BOTW_EXPORT(0x020bd55c, &constructAction<AirWallAction, 0x100161a0u>);
BOTW_EXPORT(0x020bdec4, &AirWallAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020bdf80, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
