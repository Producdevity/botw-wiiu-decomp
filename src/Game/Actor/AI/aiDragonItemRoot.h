// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DragonItemRoot : public ksys::act::ai::Ai {
  public:
    static DragonItemRoot* construct(DragonItemRoot* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    void tryActivateOnAreaEnter_();
    void tryPlayIdleXLink_();
    void updateClearFlagTimer_();
    void updateStickFlag_();
    void handleLaunchEnter_(void* child);
    void handleStickPending_();
    void tryStartLaunch_(const sead::Vector3f& actor_pos);
    void resolveTargetPos_(const sead::Vector3f& actor_pos);
    void applyHomingForce_(const sead::Vector3f& actor_pos);
    void updateEndXLinkAndDestroy_();

    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mFlyStartTime_s{};
    gptr<const be<s32>> mClearFlagTimeAtRunel_s{};
    gptr<const be<f32>> mGravity_s{};
    gptr<const be<f32>> mFlyStartHeightAtRunel_s{};
    sead::SafeString mTailXLinkEventName_s{};
    sead::SafeString mAuraXLinkEventName_s{};
    sead::SafeString mFlyPrepareXinkEventName_s{};
    sead::SafeString mFlyStartXinkEventName_s{};
    sead::SafeString mHitGroundXLinkEventName_s{};
    sead::SafeString mLightShaftXLinkEventName_s{};
    sead::SafeString mActivateXlinkEventName_s{};
    sead::SafeString mDestroySwitchGameData_s{};
    sead::SafeString mClearFlagLabel_s{};
    sead::SafeString mDropItemFlagLabel_s{};
    gptr<const sead::Vector3f> mTargetPosition_m{};
    gptr<be<bool>> mIsInitFromCarryBox_a{};
    gptr<be<bool>> mIsInsideObserverArea_a{};
    gptr<u8> mRigidBody{};
    sead::Vector3f mPrevPos{};
    sead::Vector3f mTargetPos{};
    be<f32> mFlyWaitTime{};
    u8 mFlags{};
    u8 mFlagsPad[3]{};
    be<f32> mFlyStartTimer{};
    be<f32> mClearFlagTimer{};
    be<f32> mStickTimer{};
    be<s32> mDestroyDelayTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonItemRoot, mFlyStartTime_s, 0x2c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mClearFlagTimeAtRunel_s, 0x30);
        BOTW_CHECK_OFFSET(DragonItemRoot, mGravity_s, 0x34);
        BOTW_CHECK_OFFSET(DragonItemRoot, mFlyStartHeightAtRunel_s, 0x38);
        BOTW_CHECK_OFFSET(DragonItemRoot, mTailXLinkEventName_s, 0x3c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mAuraXLinkEventName_s, 0x44);
        BOTW_CHECK_OFFSET(DragonItemRoot, mFlyPrepareXinkEventName_s, 0x4c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mFlyStartXinkEventName_s, 0x54);
        BOTW_CHECK_OFFSET(DragonItemRoot, mHitGroundXLinkEventName_s, 0x5c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mLightShaftXLinkEventName_s, 0x64);
        BOTW_CHECK_OFFSET(DragonItemRoot, mActivateXlinkEventName_s, 0x6c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mDestroySwitchGameData_s, 0x74);
        BOTW_CHECK_OFFSET(DragonItemRoot, mClearFlagLabel_s, 0x7c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mDropItemFlagLabel_s, 0x84);
        BOTW_CHECK_OFFSET(DragonItemRoot, mTargetPosition_m, 0x8c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mIsInitFromCarryBox_a, 0x90);
        BOTW_CHECK_OFFSET(DragonItemRoot, mIsInsideObserverArea_a, 0x94);
        BOTW_CHECK_OFFSET(DragonItemRoot, mRigidBody, 0x98);
        BOTW_CHECK_OFFSET(DragonItemRoot, mPrevPos, 0x9c);
        BOTW_CHECK_OFFSET(DragonItemRoot, mTargetPos, 0xa8);
        BOTW_CHECK_OFFSET(DragonItemRoot, mFlyWaitTime, 0xb4);
        BOTW_CHECK_OFFSET(DragonItemRoot, mFlags, 0xb8);
        BOTW_CHECK_OFFSET(DragonItemRoot, mFlyStartTimer, 0xbc);
        BOTW_CHECK_OFFSET(DragonItemRoot, mClearFlagTimer, 0xc0);
        BOTW_CHECK_OFFSET(DragonItemRoot, mStickTimer, 0xc4);
        BOTW_CHECK_OFFSET(DragonItemRoot, mDestroyDelayTimer, 0xc8);
    }
};
BOTW_CHECK_SIZE(DragonItemRoot, 0xcc);

} // namespace uking::ai
