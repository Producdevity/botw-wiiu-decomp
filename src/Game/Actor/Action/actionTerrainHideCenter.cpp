// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTerrainHideCenter.h"

namespace uking::action {

bool TerrainHideCenter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049013cu, 0x1049293cu, 0x1029bdc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029bdb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029bda0u>>(type);
}

BOTW_EXPORT(0x0326f000, &TerrainHideCenter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
