#include "Game/Actor/AI/aiRideHorseAI.h"

namespace uking::ai {

bool RideHorseAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490240u, 0x10492d90u, 0x102aab24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aab14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aab04u>>(type);
}

BOTW_EXPORT(0x032dca00, (&constructAiZero<RideHorseAI, kAiCtor, 0x102aaba8u>));
BOTW_EXPORT(0x032dca70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032dd628, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032dd664, &aiPostLeave);
BOTW_EXPORT(0x032dd670, &RideHorseAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
