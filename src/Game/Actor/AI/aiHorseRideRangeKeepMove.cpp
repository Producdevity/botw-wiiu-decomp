#include "Game/Actor/AI/aiHorseRideRangeKeepMove.h"

namespace uking::ai {

bool HorseRideRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c644u, 0x1048c648u, 0x10111e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10111e2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10111e1cu>>(type);
}

BOTW_EXPORT(0x026c728c, (&constructAiZero<HorseRideRangeKeepMove, kAiCtor, 0x10111ea4u>));
BOTW_EXPORT(0x026c72fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026c7ba8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c7be4, &aiPostLeave);
BOTW_EXPORT(0x026c7bf0, &HorseRideRangeKeepMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
