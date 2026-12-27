// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class StalGiantSleepNormal : public ksys::act::ai::Ai {
  public:
    static StalGiantSleepNormal* construct(StalGiantSleepNormal* self, const InitArg* arg);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mWakeRadius_s{};
    u8 mPad24[0x4c]{};
    u8 mSavedFlag70{};
    u8 mSavedFlag71{};
    u8 mFlag72{};
    u8 mPad73{};
    be<f32> mField74{};
    be<f32> mField78{};
    be<f32> mField7c{};
    be<f32> mField80{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalGiantSleepNormal, mWakeRadius_s, 0x20);
        BOTW_CHECK_OFFSET(StalGiantSleepNormal, mSavedFlag70, 0x70);
        BOTW_CHECK_OFFSET(StalGiantSleepNormal, mSavedFlag71, 0x71);
        BOTW_CHECK_OFFSET(StalGiantSleepNormal, mFlag72, 0x72);
        BOTW_CHECK_OFFSET(StalGiantSleepNormal, mField78, 0x78);
        BOTW_CHECK_OFFSET(StalGiantSleepNormal, mField7c, 0x7c);
        BOTW_CHECK_OFFSET(StalGiantSleepNormal, mField80, 0x80);
    }
};
BOTW_CHECK_SIZE(StalGiantSleepNormal, 0x84);

} // namespace uking::ai
