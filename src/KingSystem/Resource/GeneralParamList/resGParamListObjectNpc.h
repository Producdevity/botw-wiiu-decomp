// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectNpc : public GParamListObject {
  public:
    GParamListObjectNpc();

    agl::utl::Parameter<bool> mIsReactNakedPlayer;
    agl::utl::Parameter<bool> mUseAutoLabel;
    agl::utl::Parameter<bool> mIsOffPodFromWeapon;
    agl::utl::Parameter<bool> mIsRunRainWhenGoToSleep;
    agl::utl::Parameter<bool> mIsWalkUnderShelterFromRain;
    agl::utl::Parameter<bool> mIsSlowWalkOnSandAndSnow;
    agl::utl::Parameter<bool> mIsAlwaysCounterPlayerAttack;
    agl::utl::Parameter<bool> mIsNotTurnDetect;
    agl::utl::Parameter<bool> mIsNotEscapeFromTerror;
    agl::utl::Parameter<s32> mTolerantTime;
    agl::utl::Parameter<s32> mTolerantCount;
    agl::utl::Parameter<s32> mCounterRate;
    agl::utl::Parameter<sead::SafeString> mChangeSearchModeFlagName;
    agl::utl::Parameter<sead::SafeString> mOnFlagWhenDelete;
    agl::utl::Parameter<sead::SafeString> mOffFlagWhenDelete;
};
BOTW_CHECK_SIZE(GParamListObjectNpc, 0x11c);

inline GParamListObjectNpc::GParamListObjectNpc() {
    auto* const obj = &mObj;

    mIsReactNakedPlayer.init(false, "IsReactNakedPlayer", "", obj);
    mUseAutoLabel.init(true, "UseAutoLabel", "", obj);
    mIsOffPodFromWeapon.init(false, "IsOffPodFromWeapon", "", obj);
    mIsRunRainWhenGoToSleep.init(true, "IsRunRainWhenGoToSleep", "", obj);
    mIsWalkUnderShelterFromRain.init(true, "IsWalkUnderShelterFromRain", "", obj);
    mIsSlowWalkOnSandAndSnow.init(false, "IsSlowWalkOnSandAndSnow", "", obj);
    mIsAlwaysCounterPlayerAttack.init(false, "IsAlwaysCounterPlayerAttack", "", obj);
    mIsNotTurnDetect.init(false, "IsNotTurnDetect", "", obj);
    mIsNotEscapeFromTerror.init(false, "IsNotEscapeFromTerror", "", obj);
    mTolerantTime.init(20, "TolerantTime", "", obj);
    mTolerantCount.init(10, "TolerantCount", "", obj);
    mCounterRate.init(30, "CounterRate", "", obj);
    mChangeSearchModeFlagName.init("", "ChangeSearchModeFlagName", "", obj);
    mOnFlagWhenDelete.init("", "OnFlagWhenDelete", "", obj);
    mOffFlagWhenDelete.init("", "OffFlagWhenDelete", "", obj);
}

} // namespace ksys::res
