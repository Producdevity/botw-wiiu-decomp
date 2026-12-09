// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSpearThrow : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAtMnDamage_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    sead::SafeString mThrowActorName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mAttackPower_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mAtMnDamage_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mAddAttackPower_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mThrowActorName_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mTargetPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearThrow, 0x38);

} // namespace uking::ai
