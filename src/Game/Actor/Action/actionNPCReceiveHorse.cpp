// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCReceiveHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCReceiveHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489da0u, 0x10489da4u, 0x10084d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084d38u>>(type);
}

BOTW_EXPORT(0x0231c96c, &constructAction<NPCReceiveHorse, 0x10084d68u>);
BOTW_EXPORT(0x0231c9d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231cb00, &NPCReceiveHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
