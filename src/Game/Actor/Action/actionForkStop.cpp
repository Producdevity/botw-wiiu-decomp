// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStop.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkStop::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488dfcu, 0x10488e00u, 0x1005a198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1005a188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1005a178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a168u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a158u>>(type);
}

BOTW_EXPORT(0x022236bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02223808, &ForkStop::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02223658, &constructActionWithPad<ForkStop, 0x1005a1b0u, 0x023fe8ecu, 0x8u>);

} // namespace uking::action
