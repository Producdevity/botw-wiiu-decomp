// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoVisibleOn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoVisibleOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e8cu, 0x10487e90u, 0x10030e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030e28u>>(type);
}

BOTW_EXPORT(0x0215b888, &constructAction<DemoVisibleOn, 0x1003104cu>);
BOTW_EXPORT(0x0215b8ec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0215c1c0, &DemoVisibleOn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
