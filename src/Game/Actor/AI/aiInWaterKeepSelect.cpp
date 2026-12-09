// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInWaterKeepSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool InWaterKeepSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c728u, 0x1048c72cu, 0x10114a54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c074u, 0x1048c078u, 0x10114a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114a24u>>(type);
}

bool InWaterKeepSelect::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x026d83b4u, this, heap);
}

void InWaterKeepSelect::loadParams_() {
    botw::abi::call<void>(0x026d8584u, this); // uking::ai::InWaterSelect::loadParams_
    getAITreeVariable(&mIsKeepInWater_a, "IsKeepInWater");
}

BOTW_EXPORT(0x026d81d4, &InWaterKeepSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d7f14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026d8360u>);
BOTW_EXPORT(0x026d7f68, &InWaterKeepSelect::init_);
BOTW_EXPORT(0x026d804c, &InWaterKeepSelect::loadParams_);

BOTW_EXPORT(0x026d7ea8, (&constructAiZero<InWaterKeepSelect, 0x026d82d0u, 0x10114a98u, 0x4u>));

} // namespace uking::ai
