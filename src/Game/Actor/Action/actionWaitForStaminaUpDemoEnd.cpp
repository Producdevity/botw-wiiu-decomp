// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForStaminaUpDemoEnd.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitForStaminaUpDemoEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae24u, 0x1048ae28u, 0x100b7aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7a9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7a8cu>>(type);
}

BOTW_EXPORT(0x02449c88, &constructAction<WaitForStaminaUpDemoEnd, 0x100b7ac4u>);
BOTW_EXPORT(0x02449cec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02449eb8, &WaitForStaminaUpDemoEnd::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
