// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LastBossWeaponAttackRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mEnemyType_s{};
    gptr<const be<bool>> mIsStartBossBgm_s{};
    gptr<const sead::Vector3f> mChaseDist_s{};
    gptr<const sead::Vector3f> mChaseDistOffset_s{};
    gptr<const sead::Vector3f> mReappearanceDist_s{};
    gptr<const sead::Vector3f> mReappearanceDistOffset_s{};
    gptr<be<bool>> mIsAttackPatternFixed_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossWeaponAttackRoot, mEnemyType_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossWeaponAttackRoot, mIsStartBossBgm_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossWeaponAttackRoot, mChaseDist_s, 0x28);
        BOTW_CHECK_OFFSET(LastBossWeaponAttackRoot, mChaseDistOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(LastBossWeaponAttackRoot, mReappearanceDist_s, 0x30);
        BOTW_CHECK_OFFSET(LastBossWeaponAttackRoot, mReappearanceDistOffset_s, 0x34);
        BOTW_CHECK_OFFSET(LastBossWeaponAttackRoot, mIsAttackPatternFixed_d, 0x38);
    }
};
BOTW_CHECK_SIZE(LastBossWeaponAttackRoot, 0x3c);

} // namespace uking::ai
