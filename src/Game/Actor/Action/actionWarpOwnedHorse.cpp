// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpOwnedHorse.h"

namespace uking::action {

bool WarpOwnedHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae8cu, 0x1048ae90u, 0x100b8ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8a90u>>(type);
}

BOTW_EXPORT(0x0244d1e4, &WarpOwnedHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
