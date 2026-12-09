#include "Game/Actor/AI/aiAirOctaBoardBurn.h"

namespace uking::ai {

bool AirOctaBoardBurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1bcu, 0x1048b1c0u, 0x100c7c78u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x100c7c68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7c58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7c48u>>(type);
}

BOTW_EXPORT(0x024c3480, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c39dc, &aiPostLeave);
BOTW_EXPORT(0x024c3aec, &AirOctaBoardBurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024c3414, (&constructAiZero<AirOctaBoardBurn, 0x02898410u, 0x100c7cdcu, 0x4u>));

} // namespace uking::ai
