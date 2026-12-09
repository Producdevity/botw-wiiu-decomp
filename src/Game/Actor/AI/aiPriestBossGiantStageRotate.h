// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossGiantStageRotate : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mSendCommand_s{};
    gptr<const be<bool>> mSendOnThrowASEvent_s{};
    gptr<const be<bool>> mIsUseStartAction_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mSendCommand_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mSendOnThrowASEvent_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mIsUseStartAction_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(PriestBossGiantStageRotate, 0x30);

} // namespace uking::ai
