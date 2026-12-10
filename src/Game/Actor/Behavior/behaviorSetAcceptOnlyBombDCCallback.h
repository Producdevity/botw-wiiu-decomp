// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetAcceptOnlyBombDCCallback : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x04);
    gptr<const u8> mAcceptBombParam;
    gptr<const u8> mAcceptRemoteBombParam;
    BOTW_PAD(0x20, 0x14);
    u8 mAcceptBomb;
    u8 mAcceptRemoteBomb;
    BOTW_PAD(0x36, 2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptBombParam, 0x18);
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptRemoteBombParam, 0x1c);
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptBomb, 0x34);
        BOTW_CHECK_OFFSET(SetAcceptOnlyBombDCCallback, mAcceptRemoteBomb, 0x35);
    }
};
BOTW_CHECK_SIZE(SetAcceptOnlyBombDCCallback, 0x38);

} // namespace uking::behavior
