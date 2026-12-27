// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormASPlay : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mChangeOffsetDelay_s{};
    gptr<const be<f32>> mTargetSandOffset_s{};
    gptr<const be<f32>> mSandOffsetSpeed_s{};
    gptr<const be<bool>> mWaitASFinish_s{};
    gptr<const be<bool>> mWaitSandOffset_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mIsUseAtEvent_s{};
    gptr<const be<bool>> mIsUseTossAt_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mTransBoneName_s{};
    be<f32> mDelayTimer{};
    be<f32> mDelayTotal{};
    be<f32> mDelayElapsed{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormASPlay, mChangeOffsetDelay_s, 0x18);
        BOTW_CHECK_OFFSET(SandwormASPlay, mTargetSandOffset_s, 0x1c);
        BOTW_CHECK_OFFSET(SandwormASPlay, mSandOffsetSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormASPlay, mWaitASFinish_s, 0x24);
        BOTW_CHECK_OFFSET(SandwormASPlay, mWaitSandOffset_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormASPlay, mIsChangeable_s, 0x2c);
        BOTW_CHECK_OFFSET(SandwormASPlay, mIsUseAtEvent_s, 0x30);
        BOTW_CHECK_OFFSET(SandwormASPlay, mIsUseTossAt_s, 0x34);
        BOTW_CHECK_OFFSET(SandwormASPlay, mASName_s, 0x38);
        BOTW_CHECK_OFFSET(SandwormASPlay, mTransBoneName_s, 0x40);
        BOTW_CHECK_OFFSET(SandwormASPlay, mDelayTimer, 0x48);
        BOTW_CHECK_OFFSET(SandwormASPlay, mDelayTotal, 0x4c);
        BOTW_CHECK_OFFSET(SandwormASPlay, mDelayElapsed, 0x50);
    }
};
BOTW_CHECK_SIZE(SandwormASPlay, 0x54);

} // namespace uking::action
