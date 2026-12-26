// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossGiantStageRotate : public ksys::act::ai::Ai {
  public:
    static PriestBossGiantStageRotate* construct(PriestBossGiantStageRotate* self,
                                                 const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool handleAck_(const ksys::MessageAck& ack);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mSendCommand_s{};
    gptr<const be<bool>> mSendOnThrowASEvent_s{};
    gptr<const be<bool>> mIsUseStartAction_s{};
    u8 mMessageSender[0x40]{};
    u8 mFlag70{};
    BOTW_PAD(0x71, 0x73);
    u8 mFlagsE4{};
    BOTW_PAD(0xe5, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mMessageSender, 0x30);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mSendCommand_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mSendOnThrowASEvent_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mIsUseStartAction_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mFlag70, 0x70);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotate, mFlagsE4, 0xe4);
    }
};
BOTW_CHECK_SIZE(PriestBossGiantStageRotate, 0xe8);

} // namespace uking::ai
