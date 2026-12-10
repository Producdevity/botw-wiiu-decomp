// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerGrabPut : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mPutStartFrmae_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerGrabPut, mPutStartFrmae_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerGrabPut, 0x18);

} // namespace uking::action
