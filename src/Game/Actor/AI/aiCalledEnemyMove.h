// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CalledEnemyMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mLostDist_s{};
    gptr<const be<f32>> mWaitDist_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CalledEnemyMove, mLostDist_s, 0x20);
        BOTW_CHECK_OFFSET(CalledEnemyMove, mWaitDist_s, 0x24);
        BOTW_CHECK_OFFSET(CalledEnemyMove, mTargetActor_d, 0x28);
    }
};
BOTW_CHECK_SIZE(CalledEnemyMove, 0x2c);

} // namespace uking::ai
