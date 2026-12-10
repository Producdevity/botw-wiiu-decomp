// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EquipConditionSelect : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EquipConditionSelect, mWeaponIdx_s, 0x20); }
};
BOTW_CHECK_SIZE(EquipConditionSelect, 0x24);

} // namespace uking::ai
