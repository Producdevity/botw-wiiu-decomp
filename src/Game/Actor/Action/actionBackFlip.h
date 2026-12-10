// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BackFlip : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x3c]{};
    gptr<void> mRefPosVibrateChecker_a{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mPosRestRatio_s{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mNearGrHeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BackFlip, mRefPosVibrateChecker_a, 0x4c);
        BOTW_CHECK_OFFSET(BackFlip, mSpeed_s, 0x50);
        BOTW_CHECK_OFFSET(BackFlip, mPosRestRatio_s, 0x54);
        BOTW_CHECK_OFFSET(BackFlip, mJumpHeight_s, 0x58);
        BOTW_CHECK_OFFSET(BackFlip, mNearGrHeight_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(BackFlip, 0x60);

} // namespace uking::action
