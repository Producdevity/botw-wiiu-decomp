#include "Game/Actor/AI/aiPlayerDemoRoot.h"

namespace uking::ai {

bool PlayerDemoRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490200u, 0x104911a8u, 0x101df340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101df330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101df320u>>(type);
}

BOTW_EXPORT(0x02d055f8, (&constructAiZero<PlayerDemoRoot, kAiCtor, 0x101df350u>));
BOTW_EXPORT(0x02d0565c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d05714, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d05750, &aiPostLeave);
BOTW_EXPORT(0x02d0575c, &PlayerDemoRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
