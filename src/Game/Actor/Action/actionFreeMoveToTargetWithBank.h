// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FreeMoveToTargetWithBank : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    gptr<const be<f32>> mBankAngleMax_s{};
    gptr<const be<f32>> mLimitMoveAngle4Bank_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreeMoveToTargetWithBank, mBankAngleMax_s, 0x8c);
        BOTW_CHECK_OFFSET(FreeMoveToTargetWithBank, mLimitMoveAngle4Bank_s, 0x90);
    }
};
BOTW_CHECK_SIZE(FreeMoveToTargetWithBank, 0x94);

} // namespace uking::action
