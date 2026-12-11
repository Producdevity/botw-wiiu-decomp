// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();

  protected:
    be<u8> mChangeableFlag{};
    BOTW_PAD(0x11, 0x03);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerAction, mChangeableFlag, 0x10); }
};
BOTW_CHECK_SIZE(PlayerAction, 0x14);

} // namespace uking::action
