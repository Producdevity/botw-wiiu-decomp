// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasPreDeleteCb();

  protected:
    gptr<const be<s32>> mOffFlagIndexAtClipping_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    gptr<const be<s32>> mForceRecoverHitMax_s{};
    gptr<const be<s32>> mForceRecoverDamageMax_s{};
    gptr<const be<s32>> mAddForceRecoverHitNum_s{};
    gptr<const be<s32>> mAddForceRecoverDamage_s{};
    gptr<const be<s32>> mBlownOffAtWeakPointHitNum_s{};
    gptr<const be<f32>> mDemoPlayHPRate_s{};
    gptr<const be<f32>> mWeakPointDamageRate_s{};
    gptr<const be<bool>> mIsRemainBoss_s{};
    sead::SafeString mDemoName_s{};
    sead::SafeString mNormalEntryName_s{};
    sead::SafeString mAtDownEntryName_s{};
    sead::SafeString mIsPlayed_DemoFlagName_s{};
    sead::SafeString mUniqueNameMessageLabel_m{};
    u8 mPad70{};
    u8 mFlag71{};
    u8 mPad72[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossRoot, mOffFlagIndexAtClipping_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossRoot, mAddAttackPower_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossRoot, mForceRecoverHitMax_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossRoot, mForceRecoverDamageMax_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossRoot, mAddForceRecoverHitNum_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossRoot, mAddForceRecoverDamage_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossRoot, mBlownOffAtWeakPointHitNum_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossRoot, mDemoPlayHPRate_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossRoot, mWeakPointDamageRate_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossRoot, mIsRemainBoss_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossRoot, mDemoName_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossRoot, mNormalEntryName_s, 0x50);
        BOTW_CHECK_OFFSET(SiteBossRoot, mAtDownEntryName_s, 0x58);
        BOTW_CHECK_OFFSET(SiteBossRoot, mIsPlayed_DemoFlagName_s, 0x60);
        BOTW_CHECK_OFFSET(SiteBossRoot, mUniqueNameMessageLabel_m, 0x68);
        BOTW_CHECK_OFFSET(SiteBossRoot, mFlag71, 0x71);
    }
};
BOTW_CHECK_SIZE(SiteBossRoot, 0x74);

} // namespace uking::ai
