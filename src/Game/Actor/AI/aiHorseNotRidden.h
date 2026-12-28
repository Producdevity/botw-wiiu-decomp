// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseNotRidden : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  private:
    void updateTargetActorId_(ksys::act::ai::ActionBase* child);
    void checkWaitToStagger_(void* horse_ai_state);
    static void clearNavForEscape_(void* nav);
    bool tryHandlePendingTarget_(ksys::act::ai::ActionBase* child, const char* child_name,
                                 void* horse);
    bool tryTransitionFromTarget_(ksys::act::ai::ActionBase* child, const void* child_name_ss,
                                  void* target, bool skip_flag_a, bool skip_flag_b,
                                  bool byte15_and_13_zero);
    void updateIdleOrEscapeEnd_(ksys::act::ai::ActionBase* child, const void* child_name_ss,
                                void* horse, void* horse_ai_state);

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
    u8 mSub64[0x2c]{};
    be<f32> mPendingPlayerTimer{};
    u8 mPendingPlayerLink[0x0c]{};
    be<f32> mPendingPosTimer{};
    sead::Vector3f mPendingPos{};
    be<f32> mTimerB0{};
    be<f32> mTimerB4{};
    be<s32> mSavedTargetId{};
    u8 mLinkListenerBC[0x3c]{};
    be<s32> mFieldF8{};
    sead::Vector3f mEscapeTargetPos{};
    u8 mField108{};
    u8 mFlags109{};
    u8 mPad10A[2]{};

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
        BOTW_CHECK_OFFSET(HorseNotRidden, mSub64, 0x64);
        BOTW_CHECK_OFFSET(HorseNotRidden, mPendingPlayerTimer, 0x90);
        BOTW_CHECK_OFFSET(HorseNotRidden, mPendingPlayerLink, 0x94);
        BOTW_CHECK_OFFSET(HorseNotRidden, mPendingPosTimer, 0xa0);
        BOTW_CHECK_OFFSET(HorseNotRidden, mPendingPos, 0xa4);
        BOTW_CHECK_OFFSET(HorseNotRidden, mTimerB0, 0xb0);
        BOTW_CHECK_OFFSET(HorseNotRidden, mTimerB4, 0xb4);
        BOTW_CHECK_OFFSET(HorseNotRidden, mSavedTargetId, 0xb8);
        BOTW_CHECK_OFFSET(HorseNotRidden, mLinkListenerBC, 0xbc);
        BOTW_CHECK_OFFSET(HorseNotRidden, mFieldF8, 0xf8);
        BOTW_CHECK_OFFSET(HorseNotRidden, mEscapeTargetPos, 0xfc);
        BOTW_CHECK_OFFSET(HorseNotRidden, mField108, 0x108);
        BOTW_CHECK_OFFSET(HorseNotRidden, mFlags109, 0x109);
    }
};
BOTW_CHECK_SIZE(HorseNotRidden, 0x10c);

} // namespace uking::ai
