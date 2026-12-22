// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormNavMove : public ksys::act::ai::Action {
  public:
    static void destroy(SandwormNavMove* self, u32 flags);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x70);
    gptr<const be<f32>> mTargetSandOffset_s{};
    gptr<const be<f32>> mSandOffsetSpeed_s{};
    gptr<const be<f32>> mVibrateStopCheck_s{};
    gptr<const be<f32>> mVibrateCheckFrame_s{};
    gptr<const be<f32>> mVibrateMemoryStep_s{};
    gptr<void> mRefPosVibrateChecker_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormNavMove, mTargetSandOffset_s, 0x80);
        BOTW_CHECK_OFFSET(SandwormNavMove, mSandOffsetSpeed_s, 0x84);
        BOTW_CHECK_OFFSET(SandwormNavMove, mVibrateStopCheck_s, 0x88);
        BOTW_CHECK_OFFSET(SandwormNavMove, mVibrateCheckFrame_s, 0x8c);
        BOTW_CHECK_OFFSET(SandwormNavMove, mVibrateMemoryStep_s, 0x90);
        BOTW_CHECK_OFFSET(SandwormNavMove, mRefPosVibrateChecker_a, 0x94);
    }
};
BOTW_CHECK_SIZE(SandwormNavMove, 0x98);

} // namespace uking::action
