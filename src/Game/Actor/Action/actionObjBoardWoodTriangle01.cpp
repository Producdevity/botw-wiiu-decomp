// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionObjBoardWoodTriangle01.h"

namespace uking::action {

bool ObjBoardWoodTriangle01::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489efcu, 0x10489f00u, 0x10088cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088cb0u>>(type);
}

BOTW_EXPORT(0x0233e750, &ObjBoardWoodTriangle01::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
