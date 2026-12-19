// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyEscapeMove : public ksys::act::ai::Ai {
  public:
    static EnemyEscapeMove* construct(EnemyEscapeMove* self, const InitArg* arg);
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<f32>> mBehindCheckDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(EnemyEscapeMove, mBehindCheckDist_s, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyEscapeMove, 0x28);

} // namespace uking::ai
