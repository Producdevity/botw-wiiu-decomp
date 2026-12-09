// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelHighJumpAttack.h"

namespace uking::action {

bool LynelHighJumpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899f4u, 0x104899f8u, 0x1007ae80u>,
        sead::RuntimeTypeInfo::TypeNode<0x104897e0u, 0x104897dcu, 0x1007ae70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007ae38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007ae28u>>(type);
}

BOTW_EXPORT(0x022ed3cc, &LynelHighJumpAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
