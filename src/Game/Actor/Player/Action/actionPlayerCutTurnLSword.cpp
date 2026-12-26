// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutTurnLSword.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerCutTurnLSword::loadParams_() {
    getStaticParam(&mEnergyMove_s, "EnergyMove");
    getStaticParam(&mEnergyLastAttack_s, "EnergyLastAttack");
    getStaticParam(&mMaxSpeedF_s, "MaxSpeedF");
    getStaticParam(&mAccSpeed_s, "AccSpeed");
    getStaticParam(&mDecSpeed_s, "DecSpeed");
    getStaticParam(&mSpAttackRadiusMin_s, "SpAttackRadiusMin");
    getStaticParam(&mSpAttackRadiusMax_s, "SpAttackRadiusMax");
    getStaticParam(&mSpAttackRadiusAdd_s, "SpAttackRadiusAdd");
    getStaticParam(&mSpAttackCheckUnderDist_s, "SpAttackCheckUnderDist");
    getStaticParam(&mSpLargeAttackRadius_s, "SpLargeAttackRadius");
    getStaticParam(&mRumbleType_s, "RumbleType");
    getStaticParam(&mRumblePowerMin_s, "RumblePowerMin");
    getStaticParam(&mRumblePowerMax_s, "RumblePowerMax");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
}

bool PlayerCutTurnLSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feacu, 0x10490f28u, 0x101cb530u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb4e0u>>(type);
}

void PlayerCutTurnLSword::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_1 | 0x40u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_2 | 0x8000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_3 | 0x2000000u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_4 | 0x80u)));
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_5 | 0x1000u)));
    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_6 | 0x80000000u)));
    u32 res_7 = botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor));
    u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (res_7 == 0) {
        botw::abi::call<void>(0x03713120u, val_8, 0x42u, 0x21u, 0x1u, 0x0u);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, static_cast<u8>(0u));
        u16 val_9 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
        if ((val_9 & 4u) == 0u) {
            botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
            f32 fval_10 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_10);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
            detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
            f32 fres_11 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
            detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_11);
            return;
        }
        detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0xc, 0x6c, 2u);
        botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
        f32 fval_12 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_12);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
        f32 fres_13 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
        detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_13);
        return;
    } else {
        botw::abi::call<void>(0x03713120u, val_8, 0x42u, 0x21u, 0x0u, 0x0u);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, static_cast<u8>(1u));
        u16 val_14 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
        if ((val_14 & 4u) == 0u) {
            botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
            f32 fval_15 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_15);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
            detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
            f32 fres_16 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
            detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_16);
            return;
        }
        detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0xc, 0x6c, 2u);
        botw::abi::call<void>(0x02da33b0u, detail::ptrOf(mActor));
        f32 fval_17 = detail::readField<f32>(detail::ptrOf(mMaxSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1af0, fval_17);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, 1.0f);
        f32 fres_18 = botw::abi::call<f32>(0x02d68074u, detail::ptrOf(mActor));
        detail::writeField<f32>(detail::ptrOf(mActor), 0xa10, fres_18);
        return;
    }
}

bool PlayerCutTurnLSword::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c75b64, &PlayerCutTurnLSword::enter_);
BOTW_EXPORT(0x02c76fc8, &PlayerCutTurnLSword::isChangeable);
BOTW_EXPORT(0x02c7697c, &PlayerCutTurnLSword::loadParams_);

BOTW_EXPORT(0x02c76e34, &PlayerCutTurnLSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c76f74, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
