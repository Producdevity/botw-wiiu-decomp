// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GolemClimbedTimeSelect : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<s32>> mClimbTime_s{};
    gptr<be<f32>> mGolemClimbedTime_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemClimbedTimeSelect, mClimbTime_s, 0x20);
        BOTW_CHECK_OFFSET(GolemClimbedTimeSelect, mGolemClimbedTime_a, 0x24);
    }
};
BOTW_CHECK_SIZE(GolemClimbedTimeSelect, 0x28);

} // namespace uking::ai
