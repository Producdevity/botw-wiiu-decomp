// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordAfterImageAction.h"

#include "Game/Actor/Action/actionCommon.h"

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

void SiteBossSwordAfterImageAction::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x023d9e04, &SiteBossSwordAfterImageAction::calc_);
BOTW_EXPORT(0x023d9c08, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023d9f54, &SiteBossSwordAfterImageAction::loadParams_);
BOTW_EXPORT(0x023da0a8, &SiteBossSwordAfterImageAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
