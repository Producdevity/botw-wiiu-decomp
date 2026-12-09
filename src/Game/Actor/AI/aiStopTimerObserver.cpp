#include "Game/Actor/AI/aiStopTimerObserver.h"

namespace uking::ai {

bool StopTimerObserver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcd4u, 0x1048dcd8u, 0x10160048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160028u>>(type);
}

BOTW_EXPORT(0x029037b0, (&constructAiZero<StopTimerObserver, kAiCtor, 0x101600d8u>));
BOTW_EXPORT(0x02903814, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02903b64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02903ba0, &aiPostLeave);
BOTW_EXPORT(0x02903bac, &StopTimerObserver::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
