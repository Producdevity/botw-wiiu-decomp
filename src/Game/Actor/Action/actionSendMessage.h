// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SendMessage : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();
    void doSendMessage();

  protected:
    gptr<const be<s32>> mSendTiming_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SendMessage, mSendTiming_s, 0x10); }
};
BOTW_CHECK_SIZE(SendMessage, 0x14);

} // namespace uking::action
