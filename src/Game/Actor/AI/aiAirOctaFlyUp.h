// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AirOctaFlyUp : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFlyUpDuration_s{};
    gptr<be<f32>> mTargetDistance_d{};
    gptr<void> mAirOctaDataMgr_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaFlyUp, mFlyUpDuration_s, 0x20);
        BOTW_CHECK_OFFSET(AirOctaFlyUp, mTargetDistance_d, 0x24);
        BOTW_CHECK_OFFSET(AirOctaFlyUp, mAirOctaDataMgr_a, 0x28);
    }
};
BOTW_CHECK_SIZE(AirOctaFlyUp, 0x2c);

} // namespace uking::ai
