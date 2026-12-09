// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitChmFieldFromWeapon.h"

namespace uking::action {

bool ForkEmitChmFieldFromWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a6cu, 0x10488a70u, 0x100513d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888d4u, 0x104888d8u, 0x100513c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x100513b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100513a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051398u>>(type);
}

BOTW_EXPORT(0x021ff4a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022264f8u>);
BOTW_EXPORT(0x021ffa90, &ForkEmitChmFieldFromWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
