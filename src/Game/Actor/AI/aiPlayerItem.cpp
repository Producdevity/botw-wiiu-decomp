#include "Game/Actor/AI/aiPlayerItem.h"

namespace uking::ai {

bool PlayerItem::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490208u, 0x104911b0u, 0x101df698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101df688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101df678u>>(type);
}

BOTW_EXPORT(0x02d062b0, (&constructAiZero<PlayerItem, kAiCtor, 0x101df6f4u>));
BOTW_EXPORT(0x02d068a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d068e4, &aiPostLeave);
BOTW_EXPORT(0x02d068f0, &PlayerItem::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d069ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
