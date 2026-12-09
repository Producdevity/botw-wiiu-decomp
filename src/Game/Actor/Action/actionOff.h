// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Off : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mLinkTagType_s{};
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<bool>> mOffWaitRevival_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Off, mLinkTagType_s, 0x10);
        BOTW_CHECK_OFFSET(Off, mTargetIdx_s, 0x14);
        BOTW_CHECK_OFFSET(Off, mSeqBankIdx_s, 0x18);
        BOTW_CHECK_OFFSET(Off, mOffWaitRevival_s, 0x1c);
        BOTW_CHECK_OFFSET(Off, mIsIgnoreSame_s, 0x20);
        BOTW_CHECK_OFFSET(Off, mASName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(Off, 0x2c);

} // namespace uking::action
