// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WaitAndFaceLeader : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mTurnThreshold_s{};
    gptr<ksys::act::BaseProcLink> mLeaderActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaitAndFaceLeader, mTurnThreshold_s, 0x20);
        BOTW_CHECK_OFFSET(WaitAndFaceLeader, mLeaderActor_d, 0x24);
    }
};
BOTW_CHECK_SIZE(WaitAndFaceLeader, 0x28);

} // namespace uking::ai
