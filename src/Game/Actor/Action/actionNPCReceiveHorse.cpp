// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCReceiveHorse.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCReceiveHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489da0u, 0x10489da4u, 0x10084d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084d38u>>(type);
}

bool NPCReceiveHorse::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d780u);
    botw::abi::call<void>(0x0331557cu, gval_1);
    return true;
}

BOTW_EXPORT(0x0231ca24, &NPCReceiveHorse::oneShot_);
BOTW_EXPORT(0x0231c96c, &constructAction<NPCReceiveHorse, 0x10084d68u>);
BOTW_EXPORT(0x0231c9d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231cb00, &NPCReceiveHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
