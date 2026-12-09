#include "Game/Actor/AI/aiSwimEnemyNormal.h"

namespace uking::ai {

bool SwimEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd64u, 0x1048dd68u, 0x10162594u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x10162584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10162574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162564u>>(type);
}

void SwimEnemyNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x029108dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x02911490, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029114cc, &aiPostLeave);
BOTW_EXPORT(0x029114f4, &SwimEnemyNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02910cc0, &SwimEnemyNormal::loadParams_);

} // namespace uking::ai
