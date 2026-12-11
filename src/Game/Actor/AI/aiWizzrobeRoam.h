// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WizzrobeRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<void> mWizzrobeMagicWeatherUnit_a{};
    gptr<const be<s32>> mMoveCountMin_s{};
    gptr<const be<s32>> mMoveCountMax_s{};
    gptr<const be<s32>> mChangeHeightPer_s{};
    gptr<const be<s32>> mMexHeightLevel_s{};
    gptr<const be<f32>> mTerritoryRadius_s{};
    gptr<const be<f32>> mTerritoryRadiusRnd_s{};
    gptr<const be<f32>> mRetryLength_s{};
    gptr<const be<f32>> mHeightOffset_s{};
    gptr<sead::Vector3f> mCentralPos_d{};
    be<s32> mHeightLevel{};
    be<s32> mMoveCount{};
    be<s32> mMoveCountLimit{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeRoam, mWizzrobeMagicWeatherUnit_a, 0x20);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mMoveCountMin_s, 0x24);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mMoveCountMax_s, 0x28);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mChangeHeightPer_s, 0x2c);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mMexHeightLevel_s, 0x30);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mTerritoryRadius_s, 0x34);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mTerritoryRadiusRnd_s, 0x38);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mRetryLength_s, 0x3c);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mHeightOffset_s, 0x40);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mCentralPos_d, 0x44);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mHeightLevel, 0x48);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mMoveCount, 0x4c);
        BOTW_CHECK_OFFSET(WizzrobeRoam, mMoveCountLimit, 0x50);
    }
};
BOTW_CHECK_SIZE(WizzrobeRoam, 0x54);

} // namespace uking::ai
