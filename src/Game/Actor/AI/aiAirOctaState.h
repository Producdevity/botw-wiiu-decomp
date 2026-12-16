// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AirOctaState : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<f32>> mRopeGravityFactor_s{};
    gptr<const be<f32>> mBalloonMassRatio_s{};
    gptr<const be<f32>> mWindForceScale_s{};
    gptr<void> mAirOctaDataMgr_a{};
    BOTW_PAD(0x140, 0x18);
    be<s32> mVal158{};
    u8 mLink15C[0xc]{};
    u8 mLink168[0xc]{};
    BOTW_PAD(0x174, 0x38);
    be<u32> mFlags1AC{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaState, mRopeGravityFactor_s, 0x130);
        BOTW_CHECK_OFFSET(AirOctaState, mBalloonMassRatio_s, 0x134);
        BOTW_CHECK_OFFSET(AirOctaState, mWindForceScale_s, 0x138);
        BOTW_CHECK_OFFSET(AirOctaState, mAirOctaDataMgr_a, 0x13c);
        BOTW_CHECK_OFFSET(AirOctaState, mVal158, 0x158);
        BOTW_CHECK_OFFSET(AirOctaState, mLink15C, 0x15c);
        BOTW_CHECK_OFFSET(AirOctaState, mLink168, 0x168);
        BOTW_CHECK_OFFSET(AirOctaState, mFlags1AC, 0x1ac);
    }
};
BOTW_CHECK_SIZE(AirOctaState, 0x1b0);

} // namespace uking::ai
