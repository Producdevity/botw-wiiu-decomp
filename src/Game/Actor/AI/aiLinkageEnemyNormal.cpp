#include "Game/Actor/AI/aiLinkageEnemyNormal.h"

namespace uking::ai {

bool LinkageEnemyNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void LinkageEnemyNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool LinkageEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca50u, 0x1048ca54u, 0x1011fa48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x1011fa18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011fa08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011f9f8u>>(type);
}

void LinkageEnemyNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x0272ffe0, &LinkageEnemyNormal::init_);
BOTW_EXPORT(0x02730194, &LinkageEnemyNormal::leave_);
BOTW_EXPORT(0x02730560, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0273059c, &aiPostLeave);
BOTW_EXPORT(0x027305d0, &LinkageEnemyNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02730198, &LinkageEnemyNormal::loadParams_);

} // namespace uking::ai
