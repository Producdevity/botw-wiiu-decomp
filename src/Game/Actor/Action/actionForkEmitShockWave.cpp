// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitShockWave.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkEmitShockWave::loadParams_() {
    getStaticParam(&mPower_s, "Power");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mEmitIntervalTime_s, "EmitIntervalTime");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mMaxScale_s, "MaxScale");
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
    getStaticParam(&mIsIniviciblePierce_s, "IsIniviciblePierce");
    getStaticParam(&mIsHeavy_s, "IsHeavy");
    getStaticParam(&mShockWaveActorName_s, "ShockWaveActorName");
    getStaticParam(&mShockWavePartsKey_s, "ShockWavePartsKey");
}

void ForkEmitShockWave::leave_() {}

bool ForkEmitShockWave::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888e4u, 0x104888e8u, 0x10051a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051a60u>>(type);
}

void ForkEmitShockWave::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x48, static_cast<u8>(0u));
    mFlags.set(Flag_Changeable);
    detail::writeField<f32>(this, 0x60, -1.0f);
    detail::writeField<f32>(this, 0x5c, 0.0f);
    detail::writeField<f32>(this, 0x58, 0.0f);
}

BOTW_EXPORT(0x02201ae4, &ForkEmitShockWave::enter_);
BOTW_EXPORT(0x02201e5c, &ForkEmitShockWave::loadParams_);

BOTW_EXPORT(0x02201e58, &ForkEmitShockWave::leave_);
BOTW_EXPORT(0x0220249c, &ForkEmitShockWave::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
