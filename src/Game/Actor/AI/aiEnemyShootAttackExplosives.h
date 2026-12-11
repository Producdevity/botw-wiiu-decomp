// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyShootAttackExplosives : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    u8 mStatePad[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyShootAttackExplosives, mWeaponIdx_s, 0x20);
    }
};
BOTW_CHECK_SIZE(EnemyShootAttackExplosives, 0x34);

} // namespace uking::ai
