// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ZokuchoSunazarashi : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPlayerLostDis_s{};
    gptr<const be<f32>> mLeadPlayerAngle_s{};
    gptr<const be<f32>> mMoveTargetDist_s{};
    gptr<const be<f32>> mStopMoveDist_s{};
    gptr<const be<f32>> mStayAwayDist_s{};
    BOTW_PAD(0x34, 0x8);
    gptr<void> mLink3C{};
    be<s32> mLinkId40{};
    u8 mLinkFlag44{};
    BOTW_PAD(0x45, 0xf);
    u8 mFlag54{};
    u8 mFlag55{};
    u8 mFlag56{};
    BOTW_PAD(0x57, 0x19);
    u8 mSub70[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mPlayerLostDis_s, 0x20);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mLeadPlayerAngle_s, 0x24);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mMoveTargetDist_s, 0x28);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mStopMoveDist_s, 0x2c);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mStayAwayDist_s, 0x30);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mLink3C, 0x3c);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mLinkId40, 0x40);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mLinkFlag44, 0x44);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mFlag54, 0x54);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mFlag55, 0x55);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mFlag56, 0x56);
        BOTW_CHECK_OFFSET(ZokuchoSunazarashi, mSub70, 0x70);
    }
};
BOTW_CHECK_SIZE(ZokuchoSunazarashi, 0x74);

} // namespace uking::ai
