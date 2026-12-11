// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyHorseRide : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x80);
    u8 mSlotA0[0x14]{};
    u8 mSlotB4[0x14]{};
    u8 mSlotC8[0x14]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyHorseRide, mSlotA0, 0xa0);
        BOTW_CHECK_OFFSET(EnemyHorseRide, mSlotB4, 0xb4);
        BOTW_CHECK_OFFSET(EnemyHorseRide, mSlotC8, 0xc8);
    }
};
BOTW_CHECK_SIZE(EnemyHorseRide, 0xdc);

} // namespace uking::ai
