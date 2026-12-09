// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class Towing : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<s32>> mKeepMaxTime_s{};
    gptr<const be<s32>> mStopTowingDef_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mInitSpeed_s{};
    gptr<const be<f32>> mAddSpeed_s{};
    gptr<const be<f32>> mStandardSpeed_s{};
    gptr<const be<f32>> mBrakeDecSpeed_s{};
    gptr<const be<f32>> mAttFrontRate_s{};
    gptr<const be<f32>> mSandCheckLength_s{};
    gptr<const be<f32>> mSandCheckAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Towing, mKeepMaxTime_s, 0x60);
        BOTW_CHECK_OFFSET(Towing, mStopTowingDef_s, 0x64);
        BOTW_CHECK_OFFSET(Towing, mMaxSpeed_s, 0x68);
        BOTW_CHECK_OFFSET(Towing, mInitSpeed_s, 0x6c);
        BOTW_CHECK_OFFSET(Towing, mAddSpeed_s, 0x70);
        BOTW_CHECK_OFFSET(Towing, mStandardSpeed_s, 0x74);
        BOTW_CHECK_OFFSET(Towing, mBrakeDecSpeed_s, 0x78);
        BOTW_CHECK_OFFSET(Towing, mAttFrontRate_s, 0x7c);
        BOTW_CHECK_OFFSET(Towing, mSandCheckLength_s, 0x80);
        BOTW_CHECK_OFFSET(Towing, mSandCheckAngle_s, 0x84);
    }
};
BOTW_CHECK_SIZE(Towing, 0x88);

} // namespace uking::ai
