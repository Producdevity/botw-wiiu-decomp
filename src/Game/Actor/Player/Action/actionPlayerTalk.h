// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerTalk : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x14, 0x70);
    sead::SafeString mGreetingType_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerTalk, mGreetingType_d, 0x84); }
};
BOTW_CHECK_SIZE(PlayerTalk, 0x8c);

} // namespace uking::action
