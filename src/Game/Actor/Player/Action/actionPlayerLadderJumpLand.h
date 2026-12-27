// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerLadderJumpLand : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mMoveDir_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerLadderJumpLand, mMoveDir_d, 0x14); }
};
BOTW_CHECK_SIZE(PlayerLadderJumpLand, 0x18);

} // namespace uking::action
