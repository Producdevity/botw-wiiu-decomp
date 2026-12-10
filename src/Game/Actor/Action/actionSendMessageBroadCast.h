// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SendMessageBroadCast : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<s32>> mMsgType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SendMessageBroadCast, mMsgType_s, 0x14); }
};
BOTW_CHECK_SIZE(SendMessageBroadCast, 0x18);

} // namespace uking::action
