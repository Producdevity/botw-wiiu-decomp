#include "Game/Actor/AI/aiSimpleEnemyNormal.h"

namespace uking::ai {

bool SimpleEnemyNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void SimpleEnemyNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool SimpleEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da70u, 0x1048da74u, 0x101534dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x101534ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101534bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101534acu>>(type);
}

void SimpleEnemyNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x028a2ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x028a2b28, &SimpleEnemyNormal::init_);
BOTW_EXPORT(0x028a2b34, &SimpleEnemyNormal::leave_);
BOTW_EXPORT(0x028a2bc0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a2bfc, &aiPostLeave);
BOTW_EXPORT(0x028a2c2c, &SimpleEnemyNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028a2b38, &SimpleEnemyNormal::loadParams_);

} // namespace uking::ai
