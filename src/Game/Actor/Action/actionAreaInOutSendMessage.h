// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaInOutSendMessage : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mBufferNum_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AreaInOutSendMessage, mBufferNum_s, 0x1c); }
};
BOTW_CHECK_SIZE(AreaInOutSendMessage, 0x20);

} // namespace uking::action
