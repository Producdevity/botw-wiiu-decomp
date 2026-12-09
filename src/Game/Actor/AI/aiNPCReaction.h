// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCReaction : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mReactionId_d{};
    gptr<be<bool>> mIsReceiveInterest2_d{};
    sead::SafeString mMessageId_d{};
    sead::SafeString mGazeASName_d{};
    gptr<sead::Vector3f> mStaggerDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCReaction, mReactionId_d, 0x20);
        BOTW_CHECK_OFFSET(NPCReaction, mIsReceiveInterest2_d, 0x24);
        BOTW_CHECK_OFFSET(NPCReaction, mMessageId_d, 0x28);
        BOTW_CHECK_OFFSET(NPCReaction, mGazeASName_d, 0x30);
        BOTW_CHECK_OFFSET(NPCReaction, mStaggerDir_d, 0x38);
    }
};
BOTW_CHECK_SIZE(NPCReaction, 0x3c);

} // namespace uking::ai
