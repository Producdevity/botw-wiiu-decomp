// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CarryBox : public ksys::act::ai::Ai {
  public:
    void calc_();
    void leave_();
    bool updateForPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x2d);
    u8 mModeFlag{};
    BOTW_PAD(0x4e, 0x6);
    u8 mSubObj54[4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CarryBox, mModeFlag, 0x4d);
        BOTW_CHECK_OFFSET(CarryBox, mSubObj54, 0x54);
    }
};

} // namespace uking::ai
