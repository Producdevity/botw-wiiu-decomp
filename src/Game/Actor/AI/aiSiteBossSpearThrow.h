// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSpearThrow : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAtMnDamage_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    sead::SafeString mThrowActorName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<u32> mSub38{};
    u8 mFlag3C{};
    u8 mPad3D[0x3]{};
    be<f32> mTimerA{};
    be<f32> mTimerB{};
    be<f32> mTimerC{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mAttackPower_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mAtMnDamage_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mAddAttackPower_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mThrowActorName_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mTimerA, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mTimerB, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSpearThrow, mTimerC, 0x48);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearThrow, 0x4c);

} // namespace uking::ai
