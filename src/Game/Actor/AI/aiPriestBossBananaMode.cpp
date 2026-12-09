// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossBananaMode.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossBananaMode::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mHealAmount_s, "HealAmount");
    getStaticParam(&mTimeUpFrames_s, "TimeUpFrames");
    getAITreeVariable(&mReturnFromBananaMode_a, "ReturnFromBananaMode");
}

bool PriestBossBananaMode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

bool PriestBossBananaMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2c8u, 0x1048d2ccu, 0x1013bc08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013bbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013bba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013bb98u>>(type);
}

BOTW_EXPORT(0x0280e084, &PriestBossBananaMode::loadParams_);

BOTW_EXPORT(0x0280d1a8, &PriestBossBananaMode::init_);
BOTW_EXPORT(0x0280e638, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280e688, &PriestBossBananaMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
