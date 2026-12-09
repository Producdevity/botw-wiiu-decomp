#include "Game/Actor/AI/aiLastBossDemoWarpMove.h"

namespace uking::ai {

bool LastBossDemoWarpMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8acu, 0x1048c8b0u, 0x1011c764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011c754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011c744u>>(type);
}

BOTW_EXPORT(0x02719f74, (&constructAiZero<LastBossDemoWarpMove, kAiCtor, 0x1011c7e0u>));
BOTW_EXPORT(0x02719fd8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271a5b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0271a5f4, &aiPostLeave);
BOTW_EXPORT(0x0271a600, &LastBossDemoWarpMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
