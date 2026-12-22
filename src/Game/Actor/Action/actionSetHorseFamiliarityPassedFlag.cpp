// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetHorseFamiliarityPassedFlag.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetHorseFamiliarityPassedFlag::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x1046d780u);
    if (!mgr)
        return false;
    return botw::abi::tail_call<bool>(0x0331729cu, mgr);
}

bool SetHorseFamiliarityPassedFlag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4f4u, 0x1048a4f8u, 0x1009b5b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b5a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b598u>>(type);
}

BOTW_EXPORT(0x023a6540, &constructAction<SetHorseFamiliarityPassedFlag, 0x1009b5d0u>);
BOTW_EXPORT(0x023a65a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a65f8, &SetHorseFamiliarityPassedFlag::oneShot_);
BOTW_EXPORT(0x023a6704, &SetHorseFamiliarityPassedFlag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
