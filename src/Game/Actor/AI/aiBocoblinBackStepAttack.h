// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BocoblinBackStepAttack : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<s32>> mAttackRate_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(BocoblinBackStepAttack, mAttackRate_s, 0x24); }
};
BOTW_CHECK_SIZE(BocoblinBackStepAttack, 0x28);

} // namespace uking::ai
