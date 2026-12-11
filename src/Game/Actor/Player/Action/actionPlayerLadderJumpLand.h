// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerLadderJumpLand : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<be<s32>> mMoveDir_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerLadderJumpLand, mMoveDir_d, 0x14); }
};
BOTW_CHECK_SIZE(PlayerLadderJumpLand, 0x18);

} // namespace uking::action
