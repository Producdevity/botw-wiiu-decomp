// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSwordIronPileRoot : public ksys::act::ai::Ai {
  public:
    static SiteBossSwordIronPileRoot* construct(SiteBossSwordIronPileRoot* self,
                                                const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<f32>> mFallWaitCount_s{};
    gptr<const be<f32>> mFallSpeed_s{};
    gptr<const be<f32>> mSlopeRate_s{};
    gptr<const be<s32>> mAddAtkPower_m{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAttackPowerForPlayer_m{};
    gptr<const be<s32>> mAtMinDamage_m{};
    sead::SafeString mActorName_m{};
    be<u8> mFlag44{};
    be<u8> mFlag45{};
    be<u8> mFlag46{};
    BOTW_PAD(0x47, 0x01);
    be<f32> mField48{};
    be<f32> mAngle{};
    be<f32> mWaitTimer0{};
    be<f32> mWaitTimer1{};
    be<f32> mField58{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mFallWaitCount_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mFallSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mSlopeRate_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAddAtkPower_m, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAttackPower_m, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAttackPowerForPlayer_m, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAtMinDamage_m, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mActorName_m, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mFlag44, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mFlag45, 0x45);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mFlag46, 0x46);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mField48, 0x48);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mAngle, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mWaitTimer0, 0x50);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mWaitTimer1, 0x54);
        BOTW_CHECK_OFFSET(SiteBossSwordIronPileRoot, mField58, 0x58);
    }
};
BOTW_CHECK_SIZE(SiteBossSwordIronPileRoot, 0x5c);

} // namespace uking::ai
