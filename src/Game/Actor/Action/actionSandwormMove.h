// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormMove : public ksys::act::ai::Action {
  public:
    static void destroy(SandwormMove* self, u32 flags);

    bool init_(sead::Heap* heap);
    bool isChangeable() const;
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x88);
    gptr<const be<f32>> mTargetSandOffset_s{};
    gptr<const be<f32>> mSandOffsetSpeed_s{};
    gptr<const be<f32>> mVibrateStopCheck_s{};
    gptr<const be<f32>> mVibrateCheckFrame_s{};
    gptr<const be<f32>> mVibrateMemoryStep_s{};
    gptr<const be<bool>> mIsCheckAnmSeqCancel_s{};
    gptr<void> mRefPosVibrateChecker_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormMove, mTargetSandOffset_s, 0x98);
        BOTW_CHECK_OFFSET(SandwormMove, mSandOffsetSpeed_s, 0x9c);
        BOTW_CHECK_OFFSET(SandwormMove, mVibrateStopCheck_s, 0xa0);
        BOTW_CHECK_OFFSET(SandwormMove, mVibrateCheckFrame_s, 0xa4);
        BOTW_CHECK_OFFSET(SandwormMove, mVibrateMemoryStep_s, 0xa8);
        BOTW_CHECK_OFFSET(SandwormMove, mIsCheckAnmSeqCancel_s, 0xac);
        BOTW_CHECK_OFFSET(SandwormMove, mRefPosVibrateChecker_a, 0xb0);
    }
};
BOTW_CHECK_SIZE(SandwormMove, 0xb4);

} // namespace uking::action
