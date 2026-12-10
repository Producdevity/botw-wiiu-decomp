// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionResetRemainsMapState.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ResetRemainsMapState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a328u, 0x1048a32cu, 0x10095b80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095b60u>>(type);
}

bool ResetRemainsMapState::oneShot_() {
    botw::abi::call<void>(0x0307be1cu, this);
    return true;
}

BOTW_EXPORT(0x02388780, &ResetRemainsMapState::oneShot_);
BOTW_EXPORT(0x023886c8, &constructAction<ResetRemainsMapState, 0x10095ba4u>);
BOTW_EXPORT(0x0238872c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02388a68, &ResetRemainsMapState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
