// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedASPlay.h"

namespace uking::action {

bool EquipedASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488214u, 0x10488218u, 0x1003a830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003a820u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a800u>>(type);
}

BOTW_EXPORT(0x0218e510, &EquipedASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
