// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerLadderJump : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mEnergyJump_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerLadderJump, mEnergyJump_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerLadderJump, 0x18);

} // namespace uking::action
