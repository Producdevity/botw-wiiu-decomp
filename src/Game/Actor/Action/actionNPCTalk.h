// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTalk : public ksys::act::ai::Action {
  public:
    static NPCTalk* construct(NPCTalk* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mIsRemainOpeningDialog_s{};
    gptr<const be<s32>> mMinTalkTime_s{};
    gptr<be<bool>> mIsCloseMessageDialog_d{};
    gptr<be<bool>> mIsBecomingSpeaker_d{};
    gptr<be<bool>> mIsOverWriteLabelActorName_d{};
    sead::SafeString mMessageId_d{};
    sead::SafeString mASName_d{};
    BOTW_PAD(0x34, 0x58);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTalk, mIsRemainOpeningDialog_s, 0x10);
        BOTW_CHECK_OFFSET(NPCTalk, mMinTalkTime_s, 0x14);
        BOTW_CHECK_OFFSET(NPCTalk, mIsCloseMessageDialog_d, 0x18);
        BOTW_CHECK_OFFSET(NPCTalk, mIsBecomingSpeaker_d, 0x1c);
        BOTW_CHECK_OFFSET(NPCTalk, mIsOverWriteLabelActorName_d, 0x20);
        BOTW_CHECK_OFFSET(NPCTalk, mMessageId_d, 0x24);
        BOTW_CHECK_OFFSET(NPCTalk, mASName_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(NPCTalk, 0x8c);

} // namespace uking::action
