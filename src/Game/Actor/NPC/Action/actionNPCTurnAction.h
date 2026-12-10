// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTurnAction : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTurnFrame_s{};
    gptr<const be<bool>> mIsIgnoreSameKey_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTurnAction, mTurnFrame_s, 0x10);
        BOTW_CHECK_OFFSET(NPCTurnAction, mIsIgnoreSameKey_s, 0x14);
        BOTW_CHECK_OFFSET(NPCTurnAction, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(NPCTurnAction, mTargetPos_d, 0x20);
    }
};
BOTW_CHECK_SIZE(NPCTurnAction, 0x24);

} // namespace uking::action
