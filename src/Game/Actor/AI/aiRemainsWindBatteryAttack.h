// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RemainsWindBatteryAttack : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mLinks20[5 * 12]{};
    u8 mPad5c[4]{};
    u8 mModelNode60[0x10]{};
    BOTW_PAD(0x70, 0xc);
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWindBatteryAttack, mLinks20, 0x20);
        BOTW_CHECK_OFFSET(RemainsWindBatteryAttack, mModelNode60, 0x60);
        BOTW_CHECK_OFFSET(RemainsWindBatteryAttack, mTargetPos_d, 0x7c);
    }
};
BOTW_CHECK_SIZE(RemainsWindBatteryAttack, 0x80);

} // namespace uking::ai
