// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaitForKeyInput : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mValidInput_d{};
    be<u32> mKeyMask{};
    be<s32> mInputMode{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitForKeyInput, mValidInput_d, 0x10);
        BOTW_CHECK_OFFSET(WaitForKeyInput, mKeyMask, 0x14);
        BOTW_CHECK_OFFSET(WaitForKeyInput, mInputMode, 0x18);
    }
};
BOTW_CHECK_SIZE(WaitForKeyInput, 0x1c);

} // namespace uking::action
