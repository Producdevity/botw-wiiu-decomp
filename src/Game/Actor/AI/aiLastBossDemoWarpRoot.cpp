#include "Game/Actor/AI/aiLastBossDemoWarpRoot.h"

namespace uking::ai {

bool LastBossDemoWarpRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8b4u, 0x1048c8b8u, 0x1011c920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011c910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011c900u>>(type);
}

BOTW_EXPORT(0x0271a6bc, (&constructAiZero<LastBossDemoWarpRoot, kAiCtor, 0x1011ca54u>));
BOTW_EXPORT(0x0271a728, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271b128, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0271b164, &aiPostLeave);
BOTW_EXPORT(0x0271b170, &LastBossDemoWarpRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
