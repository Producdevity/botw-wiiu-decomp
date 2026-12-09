// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenMoveAttack.h"

namespace uking::action {

bool AnmDrivenMoveAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487560u, 0x10487564u, 0x10019860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x10019850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019830u>>(type);
}

BOTW_EXPORT(0x020d0ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022fa430u>);
BOTW_EXPORT(0x020d0f44, &AnmDrivenMoveAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
