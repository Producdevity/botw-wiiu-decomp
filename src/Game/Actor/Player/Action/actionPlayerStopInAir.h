// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerStopInAir : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    gptr<be<bool>> mNoFixed_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerStopInAir, mNoFixed_d, 0x14); }
};
BOTW_CHECK_SIZE(PlayerStopInAir, 0x18);

} // namespace uking::action
