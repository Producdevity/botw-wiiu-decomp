// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceEndPlayerSlow.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForceEndPlayerSlow::oneShot_() {
    if (void* slow_mgr = detail::readGlobalPtr(0x1047c258u); slow_mgr != nullptr) {
        botw::abi::call<void>(0x03792fa0u, slow_mgr, 0u);
        botw::abi::call<void>(0x03792fa0u, slow_mgr, 1u);
        botw::abi::call<void>(0x03792fa0u, slow_mgr, 2u);
    }
    botw::abi::call<void>(0x03072a38u);
    return true;
}

bool ForceEndPlayerSlow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488734u, 0x10488738u, 0x1004979cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004978cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004977cu>>(type);
}

BOTW_EXPORT(0x021dd3ec, &constructAction<ForceEndPlayerSlow, 0x100497c0u>);
BOTW_EXPORT(0x021dd450, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021dd4a4, &ForceEndPlayerSlow::oneShot_);
BOTW_EXPORT(0x021dd7c8, &ForceEndPlayerSlow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
