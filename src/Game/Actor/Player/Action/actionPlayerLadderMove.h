// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerLadderMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mDownMoveSpeed_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerLadderMove, mDownMoveSpeed_s, 0x14); }
};
BOTW_CHECK_SIZE(PlayerLadderMove, 0x18);

} // namespace uking::action
