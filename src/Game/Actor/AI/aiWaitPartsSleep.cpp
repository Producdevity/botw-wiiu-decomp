#include "Game/Actor/AI/aiWaitPartsSleep.h"

namespace uking::ai {

bool WaitPartsSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1c0u, 0x1048e1c4u, 0x1016f998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016f988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016f978u>>(type);
}

BOTW_EXPORT(0x02968918, (&constructAiZero<WaitPartsSleep, kAiCtor, 0x1016fa04u>));
BOTW_EXPORT(0x0296897c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02968eb0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02968eec, &aiPostLeave);
BOTW_EXPORT(0x02968ef8, &WaitPartsSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
