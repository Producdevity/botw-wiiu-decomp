// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SwarmRangeKeepCircleMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mUpdateCircleMoveDistance_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmRangeKeepCircleMove, mBaseDist_s, 0x20);
        BOTW_CHECK_OFFSET(SwarmRangeKeepCircleMove, mOutDist_s, 0x24);
        BOTW_CHECK_OFFSET(SwarmRangeKeepCircleMove, mSpeed_s, 0x28);
        BOTW_CHECK_OFFSET(SwarmRangeKeepCircleMove, mUpdateCircleMoveDistance_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(SwarmRangeKeepCircleMove, 0x30);

} // namespace uking::ai
