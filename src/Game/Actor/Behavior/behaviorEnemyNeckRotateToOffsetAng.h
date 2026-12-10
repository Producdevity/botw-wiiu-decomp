// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EnemyNeckRotateToOffsetAng : public ksys::act::ai::Behavior {
  public:
    static void destroy(EnemyNeckRotateToOffsetAng* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x08);
    gptr<const be<f32>> mAngleXZ;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyNeckRotateToOffsetAng, mAngleXZ, 0x1c); }
};
BOTW_CHECK_SIZE(EnemyNeckRotateToOffsetAng, 0x20);

} // namespace uking::behavior
