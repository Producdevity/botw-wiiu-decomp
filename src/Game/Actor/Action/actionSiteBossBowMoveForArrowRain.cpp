// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowMoveForArrowRain.h"

namespace uking::action {

bool SiteBossBowMoveForArrowRain::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6d0u, 0x1048a6ccu, 0x100a0828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0808u>>(type);
}

bool SiteBossBowMoveForArrowRain::init_(sead::Heap* heap) { return true; }

void SiteBossBowMoveForArrowRain::loadParams_() {
    getStaticParam(&mFirstMoveSpeed_s, "FirstMoveSpeed");
    getStaticParam(&mFirstAccelFrame_s, "FirstAccelFrame");
    getStaticParam(&mSecondMoveSpeed_s, "SecondMoveSpeed");
    getStaticParam(&mSecondAccelFrame_s, "SecondAccelFrame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mMoveTarget_s, "MoveTarget");
}

BOTW_EXPORT(0x023bf85c, &SiteBossBowMoveForArrowRain::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023bf094, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bf0e8, &SiteBossBowMoveForArrowRain::init_);
BOTW_EXPORT(0x023bf674, &SiteBossBowMoveForArrowRain::loadParams_);

} // namespace uking::action
