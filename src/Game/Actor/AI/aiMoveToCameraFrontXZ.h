// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MoveToCameraFrontXZ : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mReverseTimer_s{};
    gptr<const be<s32>> mReverseCount_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mDistFromPlayer_s{};
    gptr<const be<f32>> mMinDistFromPlayer_s{};
    gptr<const be<f32>> mAvoidPlayerDist_s{};
    gptr<const be<f32>> mAddLineCheckNavRadius_s{};
    gptr<const be<f32>> mReachableRadius_s{};
    gptr<const be<bool>> mIsSuccessByLineReachable_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mReverseTimer_s, 0x20);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mReverseCount_s, 0x24);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mWeaponIdx_s, 0x28);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mDistFromPlayer_s, 0x2c);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mMinDistFromPlayer_s, 0x30);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mAvoidPlayerDist_s, 0x34);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mAddLineCheckNavRadius_s, 0x38);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mReachableRadius_s, 0x3c);
        BOTW_CHECK_OFFSET(MoveToCameraFrontXZ, mIsSuccessByLineReachable_s, 0x40);
    }
};
BOTW_CHECK_SIZE(MoveToCameraFrontXZ, 0x44);

} // namespace uking::ai
