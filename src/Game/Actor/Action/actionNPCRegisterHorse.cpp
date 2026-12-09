// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCRegisterHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCRegisterHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489db0u, 0x10489db4u, 0x10084fdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084fbcu>>(type);
}

BOTW_EXPORT(0x0231d104, &constructAction<NPCRegisterHorse, 0x10085010u>);
BOTW_EXPORT(0x0231d168, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231d590, &NPCRegisterHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
