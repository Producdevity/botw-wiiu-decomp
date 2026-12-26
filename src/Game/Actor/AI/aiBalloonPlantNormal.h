// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include "prim/seadSafeString.h"

namespace uking::ai {

class BalloonPlantNormal : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x14]{};
    sead::FixedSafeString<64> mBalloonBodyName{};
    u8 mPad80[0x14]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(BalloonPlantNormal, mBalloonBodyName, 0x34); }
};
BOTW_CHECK_SIZE(BalloonPlantNormal, 0x94);

} // namespace uking::ai
