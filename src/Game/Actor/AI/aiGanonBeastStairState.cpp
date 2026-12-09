#include "Game/Actor/AI/aiGanonBeastStairState.h"

namespace uking::ai {

bool GanonBeastStairState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c124u, 0x1048c128u, 0x100fce98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fce88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fce78u>>(type);
}

BOTW_EXPORT(0x02639a60, (&constructAiZero<GanonBeastStairState, kAiCtor, 0x100fcf1cu>));
BOTW_EXPORT(0x02639acc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02639dc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02639e00, &aiPostLeave);
BOTW_EXPORT(0x02639e0c, &GanonBeastStairState::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
