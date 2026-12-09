// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetExtraLifeOfPlayer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetExtraLifeOfPlayer::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mProcessingMode_d, "ProcessingMode");
}

bool SetExtraLifeOfPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4c4u, 0x1048a4c8u, 0x1009aa90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009aa80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009aa70u>>(type);
}

BOTW_EXPORT(0x023a3264, &constructAction<SetExtraLifeOfPlayer, 0x1009aad4u>);
BOTW_EXPORT(0x023a32d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a33f0, &SetExtraLifeOfPlayer::loadParams_);
BOTW_EXPORT(0x023a3af4, &SetExtraLifeOfPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
