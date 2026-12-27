// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenMessageDialogTrig : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mCloseDialogOption_d{};
    gptr<be<bool>> mIsBecomingSpeaker_d{};
    gptr<be<bool>> mIsOverWriteLabelActorName_d{};
    sead::SafeString mMessageId_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenMessageDialogTrig, mCloseDialogOption_d, 0x10);
        BOTW_CHECK_OFFSET(OpenMessageDialogTrig, mIsBecomingSpeaker_d, 0x14);
        BOTW_CHECK_OFFSET(OpenMessageDialogTrig, mIsOverWriteLabelActorName_d, 0x18);
        BOTW_CHECK_OFFSET(OpenMessageDialogTrig, mMessageId_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(OpenMessageDialogTrig, 0x24);

} // namespace uking::action
