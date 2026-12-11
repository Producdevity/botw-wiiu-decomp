// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerWakeBoardReady : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<be<bool>> mCreateSelf_d{};
    sead::SafeString mUniqueName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerWakeBoardReady, mCreateSelf_d, 0x14);
        BOTW_CHECK_OFFSET(PlayerWakeBoardReady, mUniqueName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerWakeBoardReady, 0x20);

} // namespace uking::action
