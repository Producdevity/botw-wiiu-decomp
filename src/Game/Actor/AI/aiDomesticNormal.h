// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DomesticNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x240]{};
    gptr<const be<s32>> mWaitFramesAfterRunMax_s{};
    gptr<const be<s32>> mNumFailPathHomeFadeout_s{};
    gptr<const be<f32>> mDistUntilReturnToHomePos_s{};
    gptr<const be<f32>> mWaitFramesAfterRunMin_s{};
    gptr<const be<f32>> mStaggerVelocityThreshold_s{};
    gptr<const be<f32>> mDistHomePosFadeout_s{};
    gptr<sead::SafeString> mDomesticAnimalRailName_a{};
    gptr<void> mRail{};
    sead::Vector3f mHomePos{};
    be<f32> mWaitTimer{};
    be<f32> mWaitDuration{};
    be<f32> mWaitSuspend{};
    s8 mFailPathCount{};
    u8 mIsRailChecked{};
    u8 mPad29a[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DomesticNormal, mWaitFramesAfterRunMax_s, 0x260);
        BOTW_CHECK_OFFSET(DomesticNormal, mNumFailPathHomeFadeout_s, 0x264);
        BOTW_CHECK_OFFSET(DomesticNormal, mDistUntilReturnToHomePos_s, 0x268);
        BOTW_CHECK_OFFSET(DomesticNormal, mWaitFramesAfterRunMin_s, 0x26c);
        BOTW_CHECK_OFFSET(DomesticNormal, mStaggerVelocityThreshold_s, 0x270);
        BOTW_CHECK_OFFSET(DomesticNormal, mDistHomePosFadeout_s, 0x274);
        BOTW_CHECK_OFFSET(DomesticNormal, mDomesticAnimalRailName_a, 0x278);
        BOTW_CHECK_OFFSET(DomesticNormal, mRail, 0x27c);
        BOTW_CHECK_OFFSET(DomesticNormal, mHomePos, 0x280);
        BOTW_CHECK_OFFSET(DomesticNormal, mWaitTimer, 0x28c);
        BOTW_CHECK_OFFSET(DomesticNormal, mFailPathCount, 0x298);
        BOTW_CHECK_OFFSET(DomesticNormal, mIsRailChecked, 0x299);
    }
};
BOTW_CHECK_SIZE(DomesticNormal, 0x29c);

} // namespace uking::ai
