#include "Game/Actor/AI/aiStalEnemyGrabShootOwnPart.h"

namespace uking::ai {

bool StalEnemyGrabShootOwnPart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc20u, 0x1048dc24u, 0x1015cf38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015cf28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015cf18u>>(type);
}

BOTW_EXPORT(0x028ed50c, (&constructAiZero<StalEnemyGrabShootOwnPart, kAiCtor, 0x1015cfe0u>));
BOTW_EXPORT(0x028ed578, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ee288, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028ee2c4, &aiPostLeave);
BOTW_EXPORT(0x028ee2d0, &StalEnemyGrabShootOwnPart::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
