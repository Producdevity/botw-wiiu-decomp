// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SendMessage4YunBoCannon : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<s32>> mMsgType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SendMessage4YunBoCannon, mMsgType_s, 0x14); }
};
BOTW_CHECK_SIZE(SendMessage4YunBoCannon, 0x18);

} // namespace uking::action
