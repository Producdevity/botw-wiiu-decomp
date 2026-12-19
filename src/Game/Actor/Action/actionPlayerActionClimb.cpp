// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerActionClimb.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyVec3Global(void* base, s32 offset, u32 global_addr) {
    detail::writeField<u32>(base, offset + 0x0, detail::readGlobal<u32>(global_addr + 0x0u));
    detail::writeField<u32>(base, offset + 0x4, detail::readGlobal<u32>(global_addr + 0x4u));
    detail::writeField<u32>(base, offset + 0x8, detail::readGlobal<u32>(global_addr + 0x8u));
}

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

} // namespace

PlayerActionClimb* PlayerActionClimb::construct(PlayerActionClimb* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PlayerActionClimb*>(detail::allocObject(0x278u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x102b458cu);

    detail::writeField<u32>(self, 0x18, 0u);
    detail::writeField<u8>(self, 0x1d, 0u);
    detail::writeField<u32>(self, 0x10, 0xffffffffu);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u8>(self, 0x1c, 0u);

    const u32 g_db0_0 = detail::readGlobal<u32>(0x10549db0u);
    const u32 g_db0_1 = detail::readGlobal<u32>(0x10549db4u);
    const u32 g_3fd8 = detail::readGlobal<u32>(0x102b3fd8u);
    const u32 g_402c = detail::readGlobal<u32>(0x102b402cu);
    const u32 g_4030 = detail::readGlobal<u32>(0x102b4030u);
    const u32 g_4034 = detail::readGlobal<u32>(0x102b4034u);

    detail::writeField<u32>(self, 0x5c, g_db0_0);
    detail::writeField<u32>(self, 0x60, g_db0_1);
    detail::writeField<u32>(self, 0x64, g_402c);
    detail::writeField<u32>(self, 0x68, g_402c);
    detail::writeField<u32>(self, 0x6c, g_402c);
    detail::writeField<u32>(self, 0x70, g_402c);
    detail::writeField<u32>(self, 0x74, g_3fd8);

    void* sub = detail::addOffset(self, 0x78);
    detail::writeField<u32>(sub, 0x00, 0u);
    detail::writeField<u32>(sub, 0x04, 0u);
    detail::writeField<u32>(sub, 0x08, 0u);
    detail::writeField<u32>(sub, 0x0c, 0u);
    detail::writeField<u32>(sub, 0x10, g_db0_0);
    detail::writeField<u32>(sub, 0x14, g_db0_1);
    detail::writeField<u32>(sub, 0x18, g_402c);
    detail::writeField<u8>(sub, 0x1c, 0u);
    detail::writeField<u8>(sub, 0x1d, 0u);
    detail::writeField<u8>(sub, 0x1e, 0u);
    detail::writeField<u8>(sub, 0x1f, 0u);
    detail::writeField<u8>(sub, 0x20, 0u);
    detail::writeField<u8>(sub, 0x21, 0u);
    detail::writeField<u8>(sub, 0x22, 0u);
    detail::writeField<u8>(sub, 0x23, 1u);
    detail::writeField<u8>(sub, 0x24, 0u);
    copyVec3Global(sub, 0x28, 0x10549dd0u);
    copyVec3Global(sub, 0x34, 0x10549dd0u);
    copyMatrix34fIdent(sub, 0x40);
    copyMatrix34fIdent(sub, 0x70);
    detail::writeField<u32>(sub, 0xa0, g_3fd8);

    detail::writeField<u8>(self, 0x11c, 0u);
    detail::writeField<u8>(self, 0x11d, 0u);
    detail::writeField<u32>(self, 0x120, g_402c);
    detail::writeField<u32>(self, 0x124, g_3fd8);
    detail::writeField<u32>(self, 0x128, g_4030);
    detail::writeField<u8>(self, 0x12c, 0u);
    detail::writeField<u8>(self, 0x12d, 0u);

    detail::writeField<u32>(self, 0x130, g_402c);
    detail::writeField<u32>(self, 0x134, g_402c);
    detail::writeField<u32>(self, 0x138, g_402c);

    detail::writeField<u32>(self, 0x15c, g_402c);
    detail::writeField<u32>(self, 0x160, g_402c);
    detail::writeField<u32>(self, 0x164, g_4034);
    detail::writeField<u32>(self, 0x168, g_402c);
    detail::writeField<u32>(self, 0x16c, 0u);
    detail::writeField<u32>(self, 0x170, g_402c);
    detail::writeField<u32>(self, 0x174, g_3fd8);
    copyVec3Global(self, 0x178, 0x10549dd0u);
    detail::writeField<u8>(self, 0x184, 0u);
    copyVec3Global(self, 0x188, 0x10549dd0u);
    detail::writeField<u32>(self, 0x194, g_db0_0);
    detail::writeField<u32>(self, 0x198, g_db0_1);
    detail::writeField<u8>(self, 0x19c, 0u);
    copyVec3Global(self, 0x1a0, 0x10549dd0u);
    detail::writeField<u8>(self, 0x1ac, 0u);
    detail::writeField<u8>(self, 0x1ad, 0u);
    detail::writeField<u32>(self, 0x1b0, g_402c);
    detail::writeField<u32>(self, 0x1b4, g_402c);
    detail::writeField<u8>(self, 0x1b8, 1u);
    detail::writeField<u32>(self, 0x1bc, 0u);

    for (s32 off = 0x1c0; off < 0x278; off += 4)
        detail::writeField<u32>(self, off, 0u);

    return self;
}

bool PlayerActionClimb::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe40u, 0x1049325cu, 0x102b401cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b400cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b3ffcu>>(type);
}

bool PlayerActionClimb::init_(sead::Heap* heap) { return true; }

void PlayerActionClimb::loadParams_() {
    getStaticParam(&mLockingAfterJumpCnt_s, "LockingAfterJumpCnt");
    getStaticParam(&mChargeJumpLevel1Frame_s, "ChargeJumpLevel1Frame");
    getStaticParam(&mChageJumpLevel2Frame_s, "ChageJumpLevel2Frame");
    getStaticParam(&mRayCastOffsetY_s, "RayCastOffsetY");
    getStaticParam(&mEndGroundAngle_s, "EndGroundAngle");
    getStaticParam(&mBodyFixedOffset_s, "BodyFixedOffset");
    getStaticParam(&mRayCastLength_s, "RayCastLength");
    getStaticParam(&mDashAnmSpdRate_s, "DashAnmSpdRate");
    getStaticParam(&mFlickThresholdMin_s, "FlickThresholdMin");
    getStaticParam(&mFlickThresholdMax_s, "FlickThresholdMax");
    getStaticParam(&mFlickWaitToOverMaxTime_s, "FlickWaitToOverMaxTime");
    getStaticParam(&mFlickOverMaxToReturnTime_s, "FlickOverMaxToReturnTime");
    getStaticParam(&mStaminaDownAlways_s, "StaminaDownAlways");
    getStaticParam(&mStaminaDownTriggerJump_s, "StaminaDownTriggerJump");
    getStaticParam(&mStaminaDownWait_s, "StaminaDownWait");
    getStaticParam(&mForceStartMoveVelYMin_s, "ForceStartMoveVelYMin");
    getStaticParam(&mChargeJumpScaleMin_s, "ChargeJumpScaleMin");
    getStaticParam(&mChargeJumpScaleMax_s, "ChargeJumpScaleMax");
    getStaticParam(&mStaminaDownScaleInRain_s, "StaminaDownScaleInRain");
    getStaticParam(&mStaminaScaleTriggerJumpLv1_s, "StaminaScaleTriggerJumpLv1");
    getStaticParam(&mStaminaScaleTriggerJumpLv2_s, "StaminaScaleTriggerJumpLv2");
    getStaticParam(&mStaminaScaleTriggerJumpLv3_s, "StaminaScaleTriggerJumpLv3");
    getStaticParam(&mJumpScaleWhenLitteleStamina_s, "JumpScaleWhenLitteleStamina");
    getStaticParam(&mNoiseMaxSpeedMove_s, "NoiseMaxSpeedMove");
    getStaticParam(&mNoiseMaxValueMove_s, "NoiseMaxValueMove");
    getStaticParam(&mNoiseMaxValueJump_s, "NoiseMaxValueJump");
    getStaticParam(&mFallLimitWallAngle_s, "FallLimitWallAngle");
    getStaticParam(&mStaminaRateMovingUp_s, "StaminaRateMovingUp");
    getStaticParam(&mStaminaRateMovingSide_s, "StaminaRateMovingSide");
    getStaticParam(&mStaminaRateMovingDown_s, "StaminaRateMovingDown");
    getStaticParam(&mStaminaRateSlopeCenter_s, "StaminaRateSlopeCenter");
    getStaticParam(&mStaminaRateSlopeMin_s, "StaminaRateSlopeMin");
    getStaticParam(&mStaminaRateSlopeMax_s, "StaminaRateSlopeMax");
    getStaticParam(&mBodyDiffLengthMaxNormal_s, "BodyDiffLengthMaxNormal");
    getStaticParam(&mBodyDiffLengthMaxJump_s, "BodyDiffLengthMaxJump");
    getStaticParam(&mEndWaitRate_s, "EndWaitRate");
    getStaticParam(&mBaseCountSlipInRain_s, "BaseCountSlipInRain");
    getStaticParam(&mRandomCountSlipInRain_s, "RandomCountSlipInRain");
    getStaticParam(&mBaseSpeedSlipInRain_s, "BaseSpeedSlipInRain");
    getStaticParam(&mRandomSpeedSlipInRain_s, "RandomSpeedSlipInRain");
    getStaticParam(&mDownStaminaSlipInRain_s, "DownStaminaSlipInRain");
    getStaticParam(&mOcclusionCheckLength_s, "OcclusionCheckLength");
    getStaticParam(&mStaminaDownAlwaysMaxSpeed_s, "StaminaDownAlwaysMaxSpeed");
    getDynamicParam(&mEnableStartAnm_d, "EnableStartAnm");
    getDynamicParam(&mEnableClimbDown_d, "EnableClimbDown");
    getDynamicParam(&mFromParashawl_d, "FromParashawl");
}

BOTW_EXPORT(0x03340bf0, &PlayerActionClimb::construct);
BOTW_EXPORT(0x033489e0, &PlayerActionClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03348a9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03341004, &PlayerActionClimb::init_);
BOTW_EXPORT(0x03347e58, &PlayerActionClimb::loadParams_);

} // namespace uking::action
