// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ConditionReset : public ksys::act::ai::Behavior {
  public:
    void enter();
    void onChangeChild();

  protected:
    gptr<const u8> mResetBurn;
    gptr<const u8> mResetIce;
    gptr<const u8> mResetElec;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ConditionReset, mResetBurn, 0x14);
        BOTW_CHECK_OFFSET(ConditionReset, mResetIce, 0x18);
        BOTW_CHECK_OFFSET(ConditionReset, mResetElec, 0x1c);
    }
};
BOTW_CHECK_SIZE(ConditionReset, 0x20);

} // namespace uking::behavior
