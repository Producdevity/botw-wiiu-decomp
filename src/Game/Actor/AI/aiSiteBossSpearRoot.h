// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSpearRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x4]{};
    gptr<const be<s32>> mAttackStep24_s{};
    u8 mPad28[0x1c]{};
    gptr<const be<u8>> mFlag44_s{};
    u8 mPad48[0x48]{};
    gptr<const be<s32>> mThrowSpearAttackPower_s{};
    gptr<const be<s32>> mThrowSpearMinDmage_s{};
    gptr<const be<s32>> mIceSplinterAttackPower_s{};
    gptr<const be<s32>> mIceSplinterMinDamage_s{};
    be<u8> mFlagA0{};
    u8 mPadA1[0x3]{};
    u8 mSubA4[0x74]{};
    u8 mSub118[0x74]{};
    u8 mSub18c[0x74]{};
    u8 mSub200[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mAttackStep24_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mFlag44_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mThrowSpearAttackPower_s, 0x90);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mThrowSpearMinDmage_s, 0x94);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mIceSplinterAttackPower_s, 0x98);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mIceSplinterMinDamage_s, 0x9c);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mFlagA0, 0xa0);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mSubA4, 0xa4);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mSub118, 0x118);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mSub18c, 0x18c);
        BOTW_CHECK_OFFSET(SiteBossSpearRoot, mSub200, 0x200);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearRoot, 0x204);

} // namespace uking::ai
