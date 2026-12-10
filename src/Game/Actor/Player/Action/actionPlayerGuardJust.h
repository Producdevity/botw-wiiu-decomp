// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerGuardJust : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mForceSlowTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerGuardJust, mForceSlowTime_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerGuardJust, 0x18);

} // namespace uking::action
