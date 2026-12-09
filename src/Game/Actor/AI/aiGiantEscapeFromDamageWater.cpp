#include "Game/Actor/AI/aiGiantEscapeFromDamageWater.h"

namespace uking::ai {

bool GiantEscapeFromDamageWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1fcu, 0x1048c1f8u, 0x10100da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10100d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10100d88u>>(type);
}

BOTW_EXPORT(0x02653454, (&constructAiZero<GiantEscapeFromDamageWater, kAiCtor, 0x10100e4cu>));
BOTW_EXPORT(0x026534e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026544bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026544f8, &aiPostLeave);
BOTW_EXPORT(0x02654504, &GiantEscapeFromDamageWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
