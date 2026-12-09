// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmDamagedBase : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mIgnoreHitGroundTime_s{};
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mRiseSpeedMin_s{};
    gptr<const be<f32>> mSubAccRateMin_s{};
    gptr<const be<f32>> mSubAccRateMax_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<bool>> mIsCreateDeadActor_s{};
    gptr<const be<s32>> mSubUnitNum_m{};
    gptr<const be<s32>> mPatternID_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mIgnoreHitGroundTime_s, 0x10);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mTime_s, 0x14);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mRiseSpeedMin_s, 0x18);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mSubAccRateMin_s, 0x1c);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mSubAccRateMax_s, 0x20);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mIsCreateDeadActor_s, 0x28);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mSubUnitNum_m, 0x2c);
        BOTW_CHECK_OFFSET(SwarmDamagedBase, mPatternID_m, 0x30);
    }
};
BOTW_CHECK_SIZE(SwarmDamagedBase, 0x34);

} // namespace uking::action
