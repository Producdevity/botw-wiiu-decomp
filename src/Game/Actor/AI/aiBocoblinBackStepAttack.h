// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BocoblinBackStepAttack : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<be<s32>> mAttackRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BocoblinBackStepAttack, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(BocoblinBackStepAttack, mAttackRate_s, 0x24);
    }
};
BOTW_CHECK_SIZE(BocoblinBackStepAttack, 0x28);

} // namespace uking::ai
