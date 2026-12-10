// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetActorNameToGameDataString.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SetActorNameToGameDataString::loadParams_() {
    getDynamicParam(&mGameDataStringName_d, "GameDataStringName");
    getDynamicParam(&mActorName_d, "ActorName");
}

bool SetActorNameToGameDataString::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a464u, 0x1048a468u, 0x100998c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100998b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100998a0u>>(type);
}

bool SetActorNameToGameDataString::oneShot_() {
    detail::vcallAt<void>(&mActorName_d, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x18);
    auto* gval_2 = detail::readGlobalPtr(0x1046d5b0u);
    u32 res_3 = botw::abi::call<u32>(0x032041ecu, gval_2, val_1, &mGameDataStringName_d);
    return (res_3) != 0;
}

BOTW_EXPORT(0x0239daa0, &SetActorNameToGameDataString::oneShot_);
BOTW_EXPORT(0x0239da4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239db04, &SetActorNameToGameDataString::loadParams_);
BOTW_EXPORT(0x0239e03c, &SetActorNameToGameDataString::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
