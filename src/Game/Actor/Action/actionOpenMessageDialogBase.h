// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenMessageDialogBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mCloseDialogOption_d{};
    gptr<be<s32>> mMessageOpenDelayTime_d{};
    gptr<be<bool>> mIsCloseMessageDialog_d{};
    gptr<be<bool>> mIsBecomingSpeaker_d{};
    gptr<be<bool>> mIsOverWriteLabelActorName_d{};
    gptr<be<bool>> mIsWaitAS_d{};
    sead::SafeString mMessageId_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mCloseDialogOption_d, 0x10);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mMessageOpenDelayTime_d, 0x14);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsCloseMessageDialog_d, 0x18);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsBecomingSpeaker_d, 0x1c);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsOverWriteLabelActorName_d, 0x20);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mIsWaitAS_d, 0x24);
        BOTW_CHECK_OFFSET(OpenMessageDialogBase, mMessageId_d, 0x28);
    }
};
BOTW_CHECK_SIZE(OpenMessageDialogBase, 0x30);

} // namespace uking::action
