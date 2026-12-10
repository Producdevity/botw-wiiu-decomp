// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletShooter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool RemainsWaterBulletShooter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a28cu, 0x1048a288u, 0x10093a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10093a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10093a60u>>(type);
}

bool RemainsWaterBulletShooter::init_(sead::Heap* heap) { return true; }

void RemainsWaterBulletShooter::leave_() {}

void RemainsWaterBulletShooter::loadParams_() {
    getStaticParam(&mBulletType_s, "BulletType");
    getStaticParam(&mReloadCounter_s, "ReloadCounter");
    getStaticParam(&mOffsetAngle_s, "OffsetAngle");
    getStaticParam(&mUseRandRot_s, "UseRandRot");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mBaseShootParam_s, "BaseShootParam");
    getStaticParam(&mOffsetYParam_s, "OffsetYParam");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

void RemainsWaterBulletShooter::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<f32>(this, 0x3c, -1.0f);
    detail::writeField<f32>(this, 0x34, 0.0f);
    detail::writeField<f32>(this, 0x38, 0.0f);
    detail::writeField<u32>(this, 0x70, static_cast<u32>(0u));
    mFlags.set(Flag_Changeable);
    u32 res_2 = botw::abi::call<u32>(0x0237cad0u, this);
    detail::writeField<u8>(this, 0x74, static_cast<u8>((res_2 & 1u)));
    if (static_cast<s32>(res_2) > 0) {
        botw::abi::call<void>(0x0237d644u, this);
        return;
    }
    detail::setFailed(this);
    botw::abi::call<void>(0x0237d644u, this);
}

void RemainsWaterBulletShooter::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x30));
    botw::abi::call<void>(0x0237d644u, this);
}

BOTW_EXPORT(0x0237d780, &RemainsWaterBulletShooter::enter_);
BOTW_EXPORT(0x0237d7fc, &RemainsWaterBulletShooter::calc_);
BOTW_EXPORT(0x0237dc88, &RemainsWaterBulletShooter::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0237c9cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237ca20, &RemainsWaterBulletShooter::init_);
BOTW_EXPORT(0x0237d868, &RemainsWaterBulletShooter::leave_);
BOTW_EXPORT(0x0237d86c, &RemainsWaterBulletShooter::loadParams_);

} // namespace uking::action
