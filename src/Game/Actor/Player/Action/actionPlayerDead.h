// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerDead : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mRagdollChangeTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerDead, mRagdollChangeTime_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerDead, 0x18);

} // namespace uking::action
