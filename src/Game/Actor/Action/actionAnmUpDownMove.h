// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmUpDownMove : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool isFinished() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    gptr<const be<f32>> mAccRatio_s{};
    sead::SafeString mASName_s{};
    be<f32> mVelY{};
    be<f32> mAccelY{};
    be<f32> mTargetY{};
    BOTW_PAD(0x30, 8);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmUpDownMove, mPosReduceRatio_s, 0x10);
        BOTW_CHECK_OFFSET(AnmUpDownMove, mRotReduceRatio_s, 0x14);
        BOTW_CHECK_OFFSET(AnmUpDownMove, mAccRatio_s, 0x18);
        BOTW_CHECK_OFFSET(AnmUpDownMove, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(AnmUpDownMove, mVelY, 0x24);
        BOTW_CHECK_OFFSET(AnmUpDownMove, mAccelY, 0x28);
        BOTW_CHECK_OFFSET(AnmUpDownMove, mTargetY, 0x2c);
    }
};
BOTW_CHECK_SIZE(AnmUpDownMove, 0x38);

} // namespace uking::action
