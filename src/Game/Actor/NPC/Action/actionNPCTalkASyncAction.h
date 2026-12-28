// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTalkASyncAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool oneShot_();
    void loadParams_();

  protected:
    gptr<be<s32>> mDispFrame_d{};
    gptr<be<bool>> mIsChecked_d{};
    sead::SafeString mMessageId_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTalkASyncAction, mDispFrame_d, 0x10);
        BOTW_CHECK_OFFSET(NPCTalkASyncAction, mIsChecked_d, 0x14);
        BOTW_CHECK_OFFSET(NPCTalkASyncAction, mMessageId_d, 0x18);
    }
};
BOTW_CHECK_SIZE(NPCTalkASyncAction, 0x20);

} // namespace uking::action
