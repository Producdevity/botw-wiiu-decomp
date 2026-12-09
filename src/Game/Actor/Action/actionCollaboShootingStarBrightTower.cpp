// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStarBrightTower.h"

namespace uking::action {

bool CollaboShootingStarBrightTower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ce8u, 0x10487cecu, 0x1002cde8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cdd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cdc8u>>(type);
}

BOTW_EXPORT(0x02147248, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021476ec, &CollaboShootingStarBrightTower::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
