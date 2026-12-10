// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AirWallMaterialSpecify : public ksys::act::ai::Behavior {
  public:
    void enter();

  protected:
    BOTW_PAD(0x14, 0x10);
    be<s32> mMaterialType;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AirWallMaterialSpecify, mMaterialType, 0x24); }
};
BOTW_CHECK_SIZE(AirWallMaterialSpecify, 0x28);

} // namespace uking::behavior
