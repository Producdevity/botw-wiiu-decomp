// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordAfterImageAction.h"

namespace uking::action {

void SiteBossSwordAfterImageAction::loadParams_() {
    getMapUnitParam(&mCount_m, "Count");
    getAITreeVariable(&mSiteBossSwordAfterImageUnit_a, "SiteBossSwordAfterImageUnit");
}

bool SiteBossSwordAfterImageAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7b8u, 0x1048a7bcu, 0x100a4444u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4434u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4424u>>(type);
}

BOTW_EXPORT(0x023d9c08, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d9f54, &SiteBossSwordAfterImageAction::loadParams_);
BOTW_EXPORT(0x023da0a8, &SiteBossSwordAfterImageAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
