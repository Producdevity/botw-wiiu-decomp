// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CarryBox : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool updateForPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mSubObj20[0x1c]{};
    u8 mFlag3C{};
    BOTW_PAD(0x3d, 0x10);
    u8 mModeFlag{};
    BOTW_PAD(0x4e, 0x2);
    be<u32> mVal50{};
    u8 mSubObj54[0x550]{};
    u8 mSub5A4[4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CarryBox, mSubObj20, 0x20);
        BOTW_CHECK_OFFSET(CarryBox, mFlag3C, 0x3c);
        BOTW_CHECK_OFFSET(CarryBox, mModeFlag, 0x4d);
        BOTW_CHECK_OFFSET(CarryBox, mVal50, 0x50);
        BOTW_CHECK_OFFSET(CarryBox, mSubObj54, 0x54);
        BOTW_CHECK_OFFSET(CarryBox, mSub5A4, 0x5a4);
    }
};
BOTW_CHECK_SIZE(CarryBox, 0x5a8);

} // namespace uking::ai
