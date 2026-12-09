// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FollowDungeonRotateASPlay : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    gptr<const be<bool>> mIsIgnoreSame_s{};
    gptr<const be<bool>> mIsSuccessEndOnASFinish_s{};
    gptr<const be<bool>> mOnWaitRevival_s{};
    gptr<const be<bool>> mOnLinkTagBasic_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FollowDungeonRotateASPlay, mTargetIdx_s, 0x18);
        BOTW_CHECK_OFFSET(FollowDungeonRotateASPlay, mSeqBankIdx_s, 0x1c);
        BOTW_CHECK_OFFSET(FollowDungeonRotateASPlay, mIsIgnoreSame_s, 0x20);
        BOTW_CHECK_OFFSET(FollowDungeonRotateASPlay, mIsSuccessEndOnASFinish_s, 0x24);
        BOTW_CHECK_OFFSET(FollowDungeonRotateASPlay, mOnWaitRevival_s, 0x28);
        BOTW_CHECK_OFFSET(FollowDungeonRotateASPlay, mOnLinkTagBasic_s, 0x2c);
        BOTW_CHECK_OFFSET(FollowDungeonRotateASPlay, mASName_s, 0x30);
    }
};
BOTW_CHECK_SIZE(FollowDungeonRotateASPlay, 0x38);

} // namespace uking::action
