// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EndChangeableASPlay : public ksys::act::ai::Action {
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
        BOTW_CHECK_OFFSET(EndChangeableASPlay, mTargetIdx_s, 0x10);
        BOTW_CHECK_OFFSET(EndChangeableASPlay, mSeqBankIdx_s, 0x14);
        BOTW_CHECK_OFFSET(EndChangeableASPlay, mIsIgnoreSame_s, 0x18);
        BOTW_CHECK_OFFSET(EndChangeableASPlay, mASName_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(EndChangeableASPlay, 0x24);

} // namespace uking::action
