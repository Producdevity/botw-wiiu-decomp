// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class KeeseSwarmRoam : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x18);
    gptr<sead::Vector3f> mCentralPos_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(KeeseSwarmRoam, mCentralPos_d, 0x38); }
};
BOTW_CHECK_SIZE(KeeseSwarmRoam, 0x3c);

} // namespace uking::ai
