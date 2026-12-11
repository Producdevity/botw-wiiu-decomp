// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeCombat.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void WizzrobeCombat::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag318 = 0u;
    if (static_cast<s32>(*rawPtr(mSummonCount_a)) < static_cast<s32>(*rawPtr(mSummonCount_s))) {
        if (static_cast<u32>(mSub50) != 0u || static_cast<u8>(mFlag54) != 0u) {
            if (botw::abi::call<u32>(0x0378c788u, &mSub50) == 0u &&
                botw::abi::call<u32>(0x0378c7b0u, &mSub50) != 0u) {
                botw::abi::call<void>(0x0378c840u, &mSub50);
                botw::abi::call<void>(0x029811a0u, this, 0u);
            }
        } else {
            botw::abi::call<void>(0x029811a0u, this, 0u);
        }
    }

    if (botw::abi::call<u32>(0x030e9a80u, this, 0u) == 0u) {
        mFlag319 = 1u;
        const s32 roll = static_cast<s32>(randomU32(globalRandom(), 99u)) + 1;
        if (roll <= 20 && botw::abi::call<u32>(0x02981254u, this) != 0u) {
            botw::abi::call<void>(0x029813b4u, this);
            return;
        }
    }
    botw::abi::call<void>(0x029817d0u, this);
}

bool WizzrobeCombat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2f0u, 0x1048e2f4u, 0x10173cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173c38u>>(type);
}

void WizzrobeCombat::loadParams_() {
    getStaticParam(&mWeatherMagicRate_s, "WeatherMagicRate");
    getStaticParam(&mSummonRate_s, "SummonRate");
    getStaticParam(&mSummonBufferSize_s, "SummonBufferSize");
    getStaticParam(&mMaxHeightLevel_s, "MaxHeightLevel");
    getStaticParam(&mSummonCount_s, "SummonCount");
    getStaticParam(&mAttackLength_s, "AttackLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mSummonBufferKey_s, "SummonBufferKey");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getAITreeVariable(&mSummonCount_a, "SummonCount");
    getAITreeVariable(&mIsWizzrobeInBattleAreaFlag_a, "IsWizzrobeInBattleAreaFlag");
}

BOTW_EXPORT(0x029818c4, &WizzrobeCombat::enter_);
BOTW_EXPORT(0x029837e0, &WizzrobeCombat::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02982dec, &WizzrobeCombat::loadParams_);

} // namespace uking::ai
