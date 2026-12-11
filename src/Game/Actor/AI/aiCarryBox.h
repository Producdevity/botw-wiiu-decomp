// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CarryBox : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool updateForPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x2d);
    u8 mModeFlag{};
    BOTW_PAD(0x4e, 0x2);
    be<u32> mVal50{};
    u8 mSubObj54[0x550]{};
    u8 mSub5A4[4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CarryBox, mModeFlag, 0x4d);
        BOTW_CHECK_OFFSET(CarryBox, mVal50, 0x50);
        BOTW_CHECK_OFFSET(CarryBox, mSubObj54, 0x54);
        BOTW_CHECK_OFFSET(CarryBox, mSub5A4, 0x5a4);
    }
};
BOTW_CHECK_SIZE(CarryBox, 0x5a8);

} // namespace uking::ai
