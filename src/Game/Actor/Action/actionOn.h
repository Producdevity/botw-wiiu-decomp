// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class On : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mLinkTagType_s{};
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<bool>> mOnWaitRevival_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(On, mLinkTagType_s, 0x10);
        BOTW_CHECK_OFFSET(On, mTargetIdx_s, 0x14);
        BOTW_CHECK_OFFSET(On, mSeqBankIdx_s, 0x18);
        BOTW_CHECK_OFFSET(On, mOnWaitRevival_s, 0x1c);
        BOTW_CHECK_OFFSET(On, mIsIgnoreSame_s, 0x20);
        BOTW_CHECK_OFFSET(On, mASName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(On, 0x2c);

} // namespace uking::action
