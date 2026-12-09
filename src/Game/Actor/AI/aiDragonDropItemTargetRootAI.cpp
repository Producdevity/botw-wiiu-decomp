#include "Game/Actor/AI/aiDragonDropItemTargetRootAI.h"

namespace uking::ai {

bool DragonDropItemTargetRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048baa0u, 0x1048baa4u, 0x100e2520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e2510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e2500u>>(type);
}

BOTW_EXPORT(0x0256d404, (&constructAiZero<DragonDropItemTargetRootAI, kAiCtor, 0x100e2544u>));
BOTW_EXPORT(0x0256d468, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0256d768, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0256d7a4, &aiPostLeave);
BOTW_EXPORT(0x0256d7b0, &DragonDropItemTargetRootAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
