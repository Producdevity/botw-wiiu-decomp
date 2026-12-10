// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EnemyFrontNeckRotate : public ksys::act::ai::Behavior {
  public:
    static void destroy(EnemyFrontNeckRotate* self, u32 flags);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x08);
    gptr<const be<f32>> mFrontAngleXZ;

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyFrontNeckRotate, mFrontAngleXZ, 0x1c); }
};
BOTW_CHECK_SIZE(EnemyFrontNeckRotate, 0x20);

} // namespace uking::behavior
