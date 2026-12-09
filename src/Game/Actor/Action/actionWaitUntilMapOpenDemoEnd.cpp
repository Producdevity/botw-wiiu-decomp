// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitUntilMapOpenDemoEnd.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitUntilMapOpenDemoEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae64u, 0x1048ae68u, 0x100b83ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b83bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b83acu>>(type);
}

BOTW_EXPORT(0x0244b4bc, &constructAction<WaitUntilMapOpenDemoEnd, 0x100b83f0u>);
BOTW_EXPORT(0x0244b520, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244b8b8, &WaitUntilMapOpenDemoEnd::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
