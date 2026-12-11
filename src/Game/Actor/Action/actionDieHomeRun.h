// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DieHomeRun : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    be<s32> mEndState{};
    u8 mStatePad2[0x44]{};
    gptr<const be<f32>> mToStarHeight_s{};
    gptr<const be<f32>> mFallHeight_s{};
    BOTW_PAD(0xdc, 0x04);
    be<f32> mStartY{};
    BOTW_PAD(0xe4, 0x04);
    be<f32> mTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DieHomeRun, mEndState, 0x8c);
        BOTW_CHECK_OFFSET(DieHomeRun, mToStarHeight_s, 0xd4);
        BOTW_CHECK_OFFSET(DieHomeRun, mFallHeight_s, 0xd8);
        BOTW_CHECK_OFFSET(DieHomeRun, mStartY, 0xe0);
        BOTW_CHECK_OFFSET(DieHomeRun, mTimer, 0xe8);
    }
};
BOTW_CHECK_SIZE(DieHomeRun, 0xec);

} // namespace uking::action
