// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SendMessageBroadCast : public ksys::act::ai::Action {
  public:
    static SendMessageBroadCast* construct(SendMessageBroadCast* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mSendTiming_s{};
    gptr<const be<s32>> mMsgType_s{};
    u8 mTargetLink[0x0c]{};
    be<u32> mMsgId{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SendMessageBroadCast, mSendTiming_s, 0x10);
        BOTW_CHECK_OFFSET(SendMessageBroadCast, mMsgType_s, 0x14);
        BOTW_CHECK_OFFSET(SendMessageBroadCast, mTargetLink, 0x18);
        BOTW_CHECK_OFFSET(SendMessageBroadCast, mMsgId, 0x24);
    }
};
BOTW_CHECK_SIZE(SendMessageBroadCast, 0x28);

} // namespace uking::action
