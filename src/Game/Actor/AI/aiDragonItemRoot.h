// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DragonItemRoot : public ksys::act::ai::Ai {
  public:
    static DragonItemRoot* construct(DragonItemRoot* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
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
    BOTW_PAD(0x98, 0x34);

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
    }
};
BOTW_CHECK_SIZE(DragonItemRoot, 0xcc);

} // namespace uking::ai
