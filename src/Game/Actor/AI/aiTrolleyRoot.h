// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TrolleyRoot : public ksys::act::ai::Ai {
  public:
    static TrolleyRoot* construct(TrolleyRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mNearGoalDist_s{};
    gptr<const be<f32>> mNearGoalLimitSpd_s{};
    gptr<const be<f32>> mNearGoalReduceRate_s{};
    u8 mPad2c[0x5c]{};
    gptr<void> mConstraint{};
    be<u32> mSub8c{};
    BOTW_PAD(0x90, 0x0c);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TrolleyRoot, mNearGoalDist_s, 0x20);
        BOTW_CHECK_OFFSET(TrolleyRoot, mNearGoalLimitSpd_s, 0x24);
        BOTW_CHECK_OFFSET(TrolleyRoot, mNearGoalReduceRate_s, 0x28);
        BOTW_CHECK_OFFSET(TrolleyRoot, mConstraint, 0x88);
        BOTW_CHECK_OFFSET(TrolleyRoot, mSub8c, 0x8c);
    }
};
BOTW_CHECK_SIZE(TrolleyRoot, 0x9c);

} // namespace uking::ai
