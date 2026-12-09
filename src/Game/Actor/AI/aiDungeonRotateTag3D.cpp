#include "Game/Actor/AI/aiDungeonRotateTag3D.h"

namespace uking::ai {

bool DungeonRotateTag3D::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb60u, 0x1048bb64u, 0x100e58e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e58d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e58c0u>>(type);
}

BOTW_EXPORT(0x025875c4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02587600, &aiPostLeave);
BOTW_EXPORT(0x0258760c, &DungeonRotateTag3D::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
