// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TimeredPreJumpAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x50);
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mTimeRand_s{};
    be<f32> mTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TimeredPreJumpAttack, mTime_s, 0x60);
        BOTW_CHECK_OFFSET(TimeredPreJumpAttack, mTimeRand_s, 0x64);
        BOTW_CHECK_OFFSET(TimeredPreJumpAttack, mTimer, 0x68);
    }
};
BOTW_CHECK_SIZE(TimeredPreJumpAttack, 0x6c);

} // namespace uking::action
