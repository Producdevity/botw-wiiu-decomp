// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventOpenMessageTips : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mTipsType_d{};
    sead::SafeString mMessageId_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventOpenMessageTips, mTipsType_d, 0x10);
        BOTW_CHECK_OFFSET(EventOpenMessageTips, mMessageId_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventOpenMessageTips, 0x1c);

} // namespace uking::action
