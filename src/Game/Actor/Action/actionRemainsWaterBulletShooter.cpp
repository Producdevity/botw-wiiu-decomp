// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletShooter.h"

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

BOTW_EXPORT(0x0237dc88, &RemainsWaterBulletShooter::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0237c9cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237ca20, &RemainsWaterBulletShooter::init_);
BOTW_EXPORT(0x0237d868, &RemainsWaterBulletShooter::leave_);
BOTW_EXPORT(0x0237d86c, &RemainsWaterBulletShooter::loadParams_);

} // namespace uking::action
