// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetFrameASPlay : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};
    gptr<const be<f32>> mASFrame_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetFrameASPlay, mTargetIdx_s, 0x10);
        BOTW_CHECK_OFFSET(SetFrameASPlay, mSeqBankIdx_s, 0x14);
        BOTW_CHECK_OFFSET(SetFrameASPlay, mIsIgnoreSame_s, 0x18);
        BOTW_CHECK_OFFSET(SetFrameASPlay, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(SetFrameASPlay, mASFrame_m, 0x24);
    }
};
BOTW_CHECK_SIZE(SetFrameASPlay, 0x28);

} // namespace uking::action
