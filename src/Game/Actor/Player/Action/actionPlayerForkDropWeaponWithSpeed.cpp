// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerForkDropWeaponWithSpeed.h"

namespace uking::action {

bool PlayerForkDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff04u, 0x10490fa4u, 0x101cec94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a3cu, 0x10488a40u, 0x101cec84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a34u, 0x10488a38u, 0x101cec74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cec64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cec54u>>(type);
}

BOTW_EXPORT(0x02c8dd6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fcdc4u>);
BOTW_EXPORT(0x02c8e6f0, &PlayerForkDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
