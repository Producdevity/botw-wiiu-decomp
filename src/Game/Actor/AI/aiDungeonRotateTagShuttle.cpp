#include "Game/Actor/AI/aiDungeonRotateTagShuttle.h"

namespace uking::ai {

bool DungeonRotateTagShuttle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbb0u, 0x1048bbb4u, 0x100e6850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e6840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e6830u>>(type);
}

BOTW_EXPORT(0x0258a9a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0258ada8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258ade4, &aiPostLeave);
BOTW_EXPORT(0x0258adf0, &DungeonRotateTagShuttle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
