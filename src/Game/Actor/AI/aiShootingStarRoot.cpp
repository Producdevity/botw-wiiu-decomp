#include "Game/Actor/AI/aiShootingStarRoot.h"

namespace uking::ai {

bool ShootingStarRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da40u, 0x1048da44u, 0x10152b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152b50u>>(type);
}

BOTW_EXPORT(0x028a01a4, (&constructAiZero<ShootingStarRoot, kAiCtor, 0x10152c04u>));
BOTW_EXPORT(0x028a0208, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a08c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a08fc, &aiPostLeave);
BOTW_EXPORT(0x028a0908, &ShootingStarRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
