// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitHeartDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitHeartDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae2cu, 0x1048ae30u, 0x100b7be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7bd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7bc4u>>(type);
}

BOTW_EXPORT(0x02449f74, &constructAction<WaitHeartDemo, 0x100b7bfcu>);
BOTW_EXPORT(0x02449fd8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244a124, &WaitHeartDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
