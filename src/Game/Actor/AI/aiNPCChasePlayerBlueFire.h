// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NPCChasePlayerBlueFire : public ksys::act::ai::Ai {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct Timer {
        gptr<ksys::act::Actor> actor{};
        be<f32> cur{};
        be<f32> prev{};
        be<f32> step{};
    };
    BOTW_CHECK_SIZE(Timer, 0x10);

    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<f32>> mLeaveDist_s{};
    gptr<const be<f32>> mLostDist_s{};
    Timer mLostTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCChasePlayerBlueFire, mLostTimer_s, 0x20);
        BOTW_CHECK_OFFSET(NPCChasePlayerBlueFire, mNearDist_s, 0x24);
        BOTW_CHECK_OFFSET(NPCChasePlayerBlueFire, mLeaveDist_s, 0x28);
        BOTW_CHECK_OFFSET(NPCChasePlayerBlueFire, mLostDist_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCChasePlayerBlueFire, mLostTimer, 0x30);
    }
};
BOTW_CHECK_SIZE(NPCChasePlayerBlueFire, 0x40);

} // namespace uking::ai
