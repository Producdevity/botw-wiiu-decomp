// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnEnterSwapActorBase.h"

namespace uking::action {

void OnEnterSwapActorBase::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mOnGroundPos_s, "OnGroundPos");
}

bool OnEnterSwapActorBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f5cu, 0x10489f60u, 0x1008a088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1008a000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089fe0u>>(type);
}

BOTW_EXPORT(0x02342dd0, &OnEnterSwapActorBase::loadParams_);

BOTW_EXPORT(0x023430e8, &OnEnterSwapActorBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
