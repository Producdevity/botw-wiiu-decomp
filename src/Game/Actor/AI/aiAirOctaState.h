// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AirOctaState : public ksys::act::ai::Ai {
  public:
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<f32>> mRopeGravityFactor_s{};
    gptr<const be<f32>> mBalloonMassRatio_s{};
    gptr<const be<f32>> mWindForceScale_s{};
    gptr<void> mAirOctaDataMgr_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaState, mRopeGravityFactor_s, 0x130);
        BOTW_CHECK_OFFSET(AirOctaState, mBalloonMassRatio_s, 0x134);
        BOTW_CHECK_OFFSET(AirOctaState, mWindForceScale_s, 0x138);
        BOTW_CHECK_OFFSET(AirOctaState, mAirOctaDataMgr_a, 0x13c);
    }
};
BOTW_CHECK_SIZE(AirOctaState, 0x140);

} // namespace uking::ai
