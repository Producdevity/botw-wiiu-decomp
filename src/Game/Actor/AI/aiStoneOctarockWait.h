// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class StoneOctarockWait : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mGuardEndTime_s{};
    gptr<const be<s32>> mNoticeTerrorLevel_s{};
    u8 mPad28[0x18]{};
    be<f32> mGuardTime{};
    be<s32> mGuardTimeMin{};
    be<s32> mGuardTimeMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StoneOctarockWait, mGuardEndTime_s, 0x20);
        BOTW_CHECK_OFFSET(StoneOctarockWait, mNoticeTerrorLevel_s, 0x24);
        BOTW_CHECK_OFFSET(StoneOctarockWait, mGuardTime, 0x40);
        BOTW_CHECK_OFFSET(StoneOctarockWait, mGuardTimeMin, 0x44);
        BOTW_CHECK_OFFSET(StoneOctarockWait, mGuardTimeMax, 0x48);
    }
};
BOTW_CHECK_SIZE(StoneOctarockWait, 0x4c);

} // namespace uking::ai
