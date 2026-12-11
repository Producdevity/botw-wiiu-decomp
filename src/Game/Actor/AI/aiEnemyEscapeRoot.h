// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyEscapeRoot : public ksys::act::ai::Ai {
  public:
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyEscapeRoot, mTargetPos_d, 0x20); }
};
BOTW_CHECK_SIZE(EnemyEscapeRoot, 0x24);

} // namespace uking::ai
