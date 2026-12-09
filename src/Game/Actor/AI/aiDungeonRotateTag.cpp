#include "Game/Actor/AI/aiDungeonRotateTag.h"

namespace uking::ai {

bool DungeonRotateTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb58u, 0x1048bb5cu, 0x100e5774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5754u>>(type);
}

BOTW_EXPORT(0x02585f5c, (&constructAiZero<DungeonRotateTag, kAiCtor, 0x100e57acu>));
BOTW_EXPORT(0x0258620c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02586248, &aiPostLeave);
BOTW_EXPORT(0x02586254, &DungeonRotateTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02586310, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
