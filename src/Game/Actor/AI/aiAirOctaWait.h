// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AirOctaWait : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsSameChange_d{};
    gptr<void> mAirOctaDataMgr_a{};
    BOTW_PAD(0x28, 0x4);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AirOctaWait, mIsSameChange_d, 0x20);
        BOTW_CHECK_OFFSET(AirOctaWait, mAirOctaDataMgr_a, 0x24);
    }
};
BOTW_CHECK_SIZE(AirOctaWait, 0x2c);

} // namespace uking::ai
