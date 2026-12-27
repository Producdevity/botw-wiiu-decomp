// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class EnemyTreeWeaponSearchOrBattle : public ksys::act::ai::Ai {
  public:
    static EnemyTreeWeaponSearchOrBattle* construct(EnemyTreeWeaponSearchOrBattle* self,
                                                    const InitArg* arg);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad0[0xc]{};
    u8 mTargetLink[0x20]{};
    u8 mWeaponHandle[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyTreeWeaponSearchOrBattle, mTargetLink, 0x2c);
        BOTW_CHECK_OFFSET(EnemyTreeWeaponSearchOrBattle, mWeaponHandle, 0x4c);
    }
};
BOTW_CHECK_SIZE(EnemyTreeWeaponSearchOrBattle, 0x50);

} // namespace uking::ai
