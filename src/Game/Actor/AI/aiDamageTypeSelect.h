// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class DamageTypeSelect : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<u32>> mDamageType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DamageTypeSelect, mDamageType_s, 0x20); }
};
BOTW_CHECK_SIZE(DamageTypeSelect, 0x24);

} // namespace uking::ai
