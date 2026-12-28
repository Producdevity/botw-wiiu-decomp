// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerLadderUpStart : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mJumpHeight_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerLadderUpStart, mJumpHeight_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerLadderUpStart, 0x18);

} // namespace uking::action
