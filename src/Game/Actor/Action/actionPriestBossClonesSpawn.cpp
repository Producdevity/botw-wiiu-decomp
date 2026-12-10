// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossClonesSpawn.h"

namespace uking::action {

void PriestBossClonesSpawn::loadParams_() {
    botw::abi::call<void>(0x0208d074u, this); // base::loadParams_
    getStaticParam(&mASNameForAITree_s, "ASNameForAITree");
    getDynamicParam(&mDelayFrame_d, "DelayFrame");
}

bool PriestBossClonesSpawn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a144u, 0x1048a148u, 0x1008fe60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487128u, 0x10487124u, 0x1008fe38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008fe10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008fe00u>>(type);
}

bool PriestBossClonesSpawn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0208c16cu, this, heap);
}

BOTW_EXPORT(0x02363490, &PriestBossClonesSpawn::init_);
BOTW_EXPORT(0x023638d0, &PriestBossClonesSpawn::loadParams_);

BOTW_EXPORT(0x02363f60, &PriestBossClonesSpawn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
