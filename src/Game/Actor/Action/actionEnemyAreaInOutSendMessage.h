// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyAreaInOutSendMessage : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x28);
    gptr<const be<s32>> mMessageID_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyAreaInOutSendMessage, mMessageID_s, 0x38);
    }
};
BOTW_CHECK_SIZE(EnemyAreaInOutSendMessage, 0x3c);

} // namespace uking::action
