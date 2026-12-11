// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NullASPlay : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NullASPlay, mTargetIdx_s, 0x10);
        BOTW_CHECK_OFFSET(NullASPlay, mSeqBankIdx_s, 0x14);
        BOTW_CHECK_OFFSET(NullASPlay, mIsIgnoreSame_s, 0x18);
        BOTW_CHECK_OFFSET(NullASPlay, mASName_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(NullASPlay, 0x24);

} // namespace uking::action
