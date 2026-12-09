// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCRegisterAndReceiveHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCRegisterAndReceiveHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489da8u, 0x10489dacu, 0x10084e88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084e68u>>(type);
}

BOTW_EXPORT(0x0231cbbc, &constructAction<NPCRegisterAndReceiveHorse, 0x10084ebcu>);
BOTW_EXPORT(0x0231cc20, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231d048, &NPCRegisterAndReceiveHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
