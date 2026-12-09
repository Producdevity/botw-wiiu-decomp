// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeeSwarmNormal : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mEnemyNormalPad[0x284]{};
    gptr<ksys::act::Actor> mSwarm{};
    u8 mStatePad[0x58]{};
    sead::Vector3f mInitPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mSwarm, 0x2a4);
        BOTW_CHECK_OFFSET(BeeSwarmNormal, mInitPos, 0x300);
    }
};

} // namespace uking::ai
