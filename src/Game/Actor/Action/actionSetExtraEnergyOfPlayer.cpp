// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetExtraEnergyOfPlayer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetExtraEnergyOfPlayer::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mProcessingMode_d, "ProcessingMode");
}

bool SetExtraEnergyOfPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4bcu, 0x1048a4c0u, 0x1009a928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a908u>>(type);
}

BOTW_EXPORT(0x023a28cc, &constructAction<SetExtraEnergyOfPlayer, 0x1009a970u>);
BOTW_EXPORT(0x023a293c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a2aa4, &SetExtraEnergyOfPlayer::loadParams_);
BOTW_EXPORT(0x023a31a8, &SetExtraEnergyOfPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
