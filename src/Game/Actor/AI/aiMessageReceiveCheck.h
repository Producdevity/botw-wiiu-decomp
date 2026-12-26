// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::ai {

class MessageReceiveCheck : public ksys::act::ai::Ai {
  public:
    static MessageReceiveCheck* construct(MessageReceiveCheck* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mIsReceived{};
    u8 mPad21[0x3]{};
    gptr<const be<s32>> mMsgType_s{};
    actor::MessageReceiver mLinkReceiver{};
    u8 mPad4c[0x20]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MessageReceiveCheck, mIsReceived, 0x20);
        BOTW_CHECK_OFFSET(MessageReceiveCheck, mMsgType_s, 0x24);
        BOTW_CHECK_OFFSET(MessageReceiveCheck, mLinkReceiver, 0x28);
    }
};
BOTW_CHECK_SIZE(MessageReceiveCheck, 0x6c);

} // namespace uking::ai
