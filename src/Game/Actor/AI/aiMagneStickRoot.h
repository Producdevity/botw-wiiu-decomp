// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MagneStickRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mDefaultConnectionDistance_s{};
    gptr<const be<f32>> mCollideRadiusFactor_s{};
    gptr<const be<f32>> mCollideRadius_m{};
    gptr<const be<bool>> mJoinSystemGroup_m{};
    gptr<const be<bool>> mRegistFromBeginning_m{};
    gptr<const be<bool>> mIgnoreObstacle_m{};
    gptr<be<bool>> mIsTargetFixedAcceptor_a{};
    u8 mPad40{};
    be<u8> mIsFixed{};
    u8 mPad42[2]{};
    be<u32> mField44{};
    be<f32> mField48{};
    be<f32> mField4c{};
    be<f32> mBodyHeight{};
    be<f32> mTimer{};
    be<f32> mTimerMax{};
    be<f32> mTimerState{};
    be<u32> mSensorHandle{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MagneStickRoot, mDefaultConnectionDistance_s, 0x24);
        BOTW_CHECK_OFFSET(MagneStickRoot, mCollideRadiusFactor_s, 0x28);
        BOTW_CHECK_OFFSET(MagneStickRoot, mCollideRadius_m, 0x2c);
        BOTW_CHECK_OFFSET(MagneStickRoot, mJoinSystemGroup_m, 0x30);
        BOTW_CHECK_OFFSET(MagneStickRoot, mRegistFromBeginning_m, 0x34);
        BOTW_CHECK_OFFSET(MagneStickRoot, mIgnoreObstacle_m, 0x38);
        BOTW_CHECK_OFFSET(MagneStickRoot, mIsTargetFixedAcceptor_a, 0x3c);
        BOTW_CHECK_OFFSET(MagneStickRoot, mField44, 0x44);
        BOTW_CHECK_OFFSET(MagneStickRoot, mField48, 0x48);
        BOTW_CHECK_OFFSET(MagneStickRoot, mField4c, 0x4c);
        BOTW_CHECK_OFFSET(MagneStickRoot, mBodyHeight, 0x50);
        BOTW_CHECK_OFFSET(MagneStickRoot, mTimer, 0x54);
        BOTW_CHECK_OFFSET(MagneStickRoot, mTimerMax, 0x58);
        BOTW_CHECK_OFFSET(MagneStickRoot, mTimerState, 0x5c);
        BOTW_CHECK_OFFSET(MagneStickRoot, mSensorHandle, 0x60);
    }
};
BOTW_CHECK_SIZE(MagneStickRoot, 0x64);

} // namespace uking::ai
