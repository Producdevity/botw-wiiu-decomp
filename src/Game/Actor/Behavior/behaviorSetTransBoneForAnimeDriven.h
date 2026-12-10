// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetTransBoneForAnimeDriven : public ksys::act::ai::Behavior {
  public:
    void enter();
    void leave();

  protected:
    sead::SafeString mBoneName;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SetTransBoneForAnimeDriven, mBoneName, 0x14); }
};
BOTW_CHECK_SIZE(SetTransBoneForAnimeDriven, 0x1c);

} // namespace uking::behavior
