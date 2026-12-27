// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseNotRidden : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mEscapeCountThreshold_s{};
    gptr<const be<f32>> mNearHorseAssociationDistance_s{};
    gptr<const be<f32>> mEscapeDelayFramesMin_s{};
    gptr<const be<f32>> mEscapeDelayFramesMax_s{};
    gptr<const be<f32>> mCallDelayFrames_s{};
    gptr<const be<f32>> mAttackFrontDistance_s{};
    gptr<const be<f32>> mAttackFrontAngleCos_s{};
    gptr<const be<f32>> mAttackBackDistance_s{};
    gptr<const be<f32>> mAttackBackAngleCos_s{};
    gptr<const be<f32>> mAttackDefinitelyDistance_s{};
    gptr<const be<f32>> mAttackIntervalFrames_s{};
    gptr<const be<f32>> mMoveAttackCLOSDistanceByRadius_s{};
    gptr<const be<f32>> mCarriedItemCosThresholdForEat_s{};
    gptr<const be<f32>> mStaggerVelocityThreshold_s{};
    gptr<const sead::Vector3f> mCarriedItemPosRTYOffset_s{};
    gptr<const sead::Vector3f> mCarriedItemPosRTYWidth_s{};
    gptr<be<s32>> mChildSelectAtFirst_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseNotRidden, mEscapeCountThreshold_s, 0x20);
        BOTW_CHECK_OFFSET(HorseNotRidden, mNearHorseAssociationDistance_s, 0x24);
        BOTW_CHECK_OFFSET(HorseNotRidden, mEscapeDelayFramesMin_s, 0x28);
        BOTW_CHECK_OFFSET(HorseNotRidden, mEscapeDelayFramesMax_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseNotRidden, mCallDelayFrames_s, 0x30);
        BOTW_CHECK_OFFSET(HorseNotRidden, mAttackFrontDistance_s, 0x34);
        BOTW_CHECK_OFFSET(HorseNotRidden, mAttackFrontAngleCos_s, 0x38);
        BOTW_CHECK_OFFSET(HorseNotRidden, mAttackBackDistance_s, 0x3c);
        BOTW_CHECK_OFFSET(HorseNotRidden, mAttackBackAngleCos_s, 0x40);
        BOTW_CHECK_OFFSET(HorseNotRidden, mAttackDefinitelyDistance_s, 0x44);
        BOTW_CHECK_OFFSET(HorseNotRidden, mAttackIntervalFrames_s, 0x48);
        BOTW_CHECK_OFFSET(HorseNotRidden, mMoveAttackCLOSDistanceByRadius_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseNotRidden, mCarriedItemCosThresholdForEat_s, 0x50);
        BOTW_CHECK_OFFSET(HorseNotRidden, mStaggerVelocityThreshold_s, 0x54);
        BOTW_CHECK_OFFSET(HorseNotRidden, mCarriedItemPosRTYOffset_s, 0x58);
        BOTW_CHECK_OFFSET(HorseNotRidden, mCarriedItemPosRTYWidth_s, 0x5c);
        BOTW_CHECK_OFFSET(HorseNotRidden, mChildSelectAtFirst_d, 0x60);
    }
};
BOTW_CHECK_SIZE(HorseNotRidden, 0x64);

} // namespace uking::ai
