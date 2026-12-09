// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WillBallRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mMagneLightningTime_s{};
    gptr<const be<s32>> mMinimizedTime_s{};
    gptr<const be<f32>> mImmidiateLightningXZ_s{};
    gptr<const be<f32>> mImmidiateLightningY_s{};
    gptr<const be<f32>> mImmidiateLightningXZTarget_s{};
    gptr<const be<f32>> mImmidiateLightningYTarget_s{};
    gptr<const be<f32>> mLightningTimeMinimizeDist_s{};
    gptr<const be<bool>> mIsExplode_s{};
    gptr<const be<s32>> mCount_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallRoot, mMagneLightningTime_s, 0x20);
        BOTW_CHECK_OFFSET(WillBallRoot, mMinimizedTime_s, 0x24);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningXZ_s, 0x28);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningY_s, 0x2c);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningXZTarget_s, 0x30);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningYTarget_s, 0x34);
        BOTW_CHECK_OFFSET(WillBallRoot, mLightningTimeMinimizeDist_s, 0x38);
        BOTW_CHECK_OFFSET(WillBallRoot, mIsExplode_s, 0x3c);
        BOTW_CHECK_OFFSET(WillBallRoot, mCount_m, 0x40);
    }
};
BOTW_CHECK_SIZE(WillBallRoot, 0x44);

} // namespace uking::ai
