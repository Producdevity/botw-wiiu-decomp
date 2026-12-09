#include "Game/Actor/AI/aiSunazarashiTowing.h"

namespace uking::ai {

bool SunazarashiTowing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd2cu, 0x1048dd30u, 0x101613e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101613d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101613c8u>>(type);
}

BOTW_EXPORT(0x02909f80, (&constructAiZero<SunazarashiTowing, kAiCtor, 0x101614a8u>));
BOTW_EXPORT(0x02909fe4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290a5b0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0290a5ec, &aiPostLeave);
BOTW_EXPORT(0x0290a5f8, &SunazarashiTowing::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
