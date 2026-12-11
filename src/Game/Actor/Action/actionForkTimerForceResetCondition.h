// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkTimerForceResetCondition : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    be<f32> mTimer18{};
    BOTW_PAD(0x1c, 0x8);
    gptr<const be<s32>> mResetCondition_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkTimerForceResetCondition, mTimer18, 0x18);
        BOTW_CHECK_OFFSET(ForkTimerForceResetCondition, mResetCondition_s, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkTimerForceResetCondition, 0x28);

} // namespace uking::action
