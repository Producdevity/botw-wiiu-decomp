// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhase.h"

namespace uking::ai {

void PriestBossPhase::loadParams_() {
    botw::abi::call<void>(0x02830000u, this); // uking::ai::PriestBossMeta::loadParams_
    getStaticParam(&mPercentLifeTransition_s, "PercentLifeTransition");
    getStaticParam(&mPercentLifePrevious_s, "PercentLifePrevious");
}

bool PriestBossPhase::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028303c4u, this, heap);
}

bool PriestBossPhase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d4c4u, 0x1048d4c8u, 0x10141604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486fb0u, 0x1048d4a0u, 0x101415f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101415e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101415d4u>>(type);
}

BOTW_EXPORT(0x028354c8, &PriestBossPhase::loadParams_);

BOTW_EXPORT(0x02834298, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0282fe60u>);
BOTW_EXPORT(0x02834c04, &PriestBossPhase::init_);
BOTW_EXPORT(0x0283641c, &PriestBossPhase::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
