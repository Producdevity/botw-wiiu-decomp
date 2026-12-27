// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerHoldUpDRC : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<be<bool>> mIsContinued_d{};
    sead::SafeString mASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerHoldUpDRC, mIsContinued_d, 0x14);
        BOTW_CHECK_OFFSET(PlayerHoldUpDRC, mASName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerHoldUpDRC, 0x20);

} // namespace uking::action
