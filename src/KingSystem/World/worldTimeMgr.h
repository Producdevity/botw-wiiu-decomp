// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"

namespace ksys::world {

using FlagHandle = u32;
inline constexpr FlagHandle InvalidFlagHandle = 0xffffffffu;

class TimeMgr {
  public:
    struct AnimalMasterController {
        be<FlagHandle> appearance_flag;
        be<FlagHandle> existence_flag;
        be<s32> state;
        be<s32> appearance_hour;
        be<s32> valid_hour;
        be<u8> start_day_of_week;
        u8 _pad[3];
    };
    BOTW_CHECK_SIZE(AnimalMasterController, 0x18);

    void callBloodMoonDemo();
    void loadFlags();

    BOTW_PAD(0x00, 0x18);
    be<s32> mTimeDivision;
    BOTW_PAD(0x1c, 0x64);
    AnimalMasterController mAnimalMasterCtrl;
    be<f32> mTime;
    BOTW_PAD(0x9c, 0x0c);
    be<f32> mBloodMoonTimer;
    BOTW_PAD(0xac, 0x08);
    be<FlagHandle> mTimeFlag;
    be<FlagHandle> mNumberOfDaysFlag;
    be<FlagHandle> mTimeDivisionFlag;
    be<FlagHandle> mIsDaytimeFlag;
    be<FlagHandle> mIsNighttimeFlag;
    be<FlagHandle> mIsPlayedDemo103Flag;
    be<FlagHandle> mDemo997Flag;
    be<FlagHandle> mFindDungeonActivatedFlag;
    be<FlagHandle> mIsMorningAFlag;
    be<FlagHandle> mIsMorningBFlag;
    be<FlagHandle> mIsNoonAFlag;
    be<FlagHandle> mIsNoonBFlag;
    be<FlagHandle> mIsEveningAFlag;
    be<FlagHandle> mIsEveningBFlag;
    be<FlagHandle> mIsNightAFlag;
    be<FlagHandle> mIsNightBFlag;
    be<FlagHandle> mWaterRelicRainStopFlag;
    be<FlagHandle> mIsGetPlayerStole2Flag;
    be<FlagHandle> mBloodyDayFlag;
    be<FlagHandle> mBloodyMoonTimerFlag;
    be<FlagHandle> mBloodyEndReserveTimerFlag;
    be<FlagHandle> mIsInHyruleCastleAreaFlag;
    be<FlagHandle> mLastBossGanonBeastGenerateFlag;
    be<FlagHandle> mWindRelicBattleStartFlag;
    be<FlagHandle> mElectricRelicBattleFlag;
    be<FlagHandle> mWaterRelicBattleTimeFlag;
    be<s32> mNumberOfDays;
    be<FlagHandle> mBloodyMoonProhibitionFlag;
    be<s32> mBloodyEndReserveTimer;
};

BOTW_CHECK_OFFSET(TimeMgr, mTimeDivision, 0x18);
BOTW_CHECK_OFFSET(TimeMgr, mAnimalMasterCtrl, 0x80);
BOTW_CHECK_OFFSET(TimeMgr, mTime, 0x98);
BOTW_CHECK_OFFSET(TimeMgr, mBloodMoonTimer, 0xa8);
BOTW_CHECK_OFFSET(TimeMgr, mTimeFlag, 0xb4);
BOTW_CHECK_OFFSET(TimeMgr, mNumberOfDaysFlag, 0xb8);
BOTW_CHECK_OFFSET(TimeMgr, mTimeDivisionFlag, 0xbc);
BOTW_CHECK_OFFSET(TimeMgr, mIsDaytimeFlag, 0xc0);
BOTW_CHECK_OFFSET(TimeMgr, mBloodyMoonTimerFlag, 0x100);
BOTW_CHECK_OFFSET(TimeMgr, mBloodyEndReserveTimerFlag, 0x104);
BOTW_CHECK_OFFSET(TimeMgr, mIsInHyruleCastleAreaFlag, 0x108);
BOTW_CHECK_OFFSET(TimeMgr, mNumberOfDays, 0x11c);
BOTW_CHECK_OFFSET(TimeMgr, mBloodyMoonProhibitionFlag, 0x120);
BOTW_CHECK_OFFSET(TimeMgr, mBloodyEndReserveTimer, 0x124);

} // namespace ksys::world
