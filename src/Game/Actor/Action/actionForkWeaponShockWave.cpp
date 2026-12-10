// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponShockWave.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkWeaponShockWave::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mShockWaveRadius_s, "ShockWaveRadius");
    getStaticParam(&mUnderRayLength_s, "UnderRayLength");
}

bool ForkWeaponShockWave::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e94u, 0x10488e98u, 0x1005bd50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005bd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005bd30u>>(type);
}

void ForkWeaponShockWave::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02229798, &ForkWeaponShockWave::enter_);
BOTW_EXPORT(0x02229c50, &ForkWeaponShockWave::loadParams_);

BOTW_EXPORT(0x02229744, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0222a0d4, &ForkWeaponShockWave::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
