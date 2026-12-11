// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/World/worldTimeMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace ksys::world {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kEventMgrInstance = 0x1046d3acu;
constexpr u32 kEventOrderParamCtor = 0x031cf5fcu;
constexpr u32 kEventOrderParamDtor = 0x031cf8d0u;
constexpr u32 kCallEvent = 0x031c85e8u;

constexpr u32 kGdtMgrInstance = 0x1046d5b0u;
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kCalcStringHash = 0x030c5d30u;
constexpr u32 kFindFlagIdx = 0x03208cd4u;
constexpr u32 kBoolFlagArrayOffset = 4u;
constexpr u32 kS32FlagArrayOffset = 16u;
constexpr u32 kF32FlagArrayOffset = 28u;
constexpr u32 kGetS32Value = 0x0320f9b4u;
constexpr u32 kGetF32Value = 0x0320f9c4u;
constexpr u32 kAnimalMasterLoadFlags = 0x0365e934u;

constexpr u32 kFlagHandleVersionBit = 0x8000u;
#endif

struct GdtManagerView {
    BOTW_PAD(0x00, 0x70c);
    gptr<gptr<void>> mParamBufferPtr;
    gptr<gptr<void>> mReadParamBufferPtr;
    be<u8> mReadFlag;
    BOTW_PAD(0x715, 0x1b);
    be<u32> mBitFlags;
    BOTW_PAD(0x734, 0x0c);
    be<u32> mFlagHandleVersion;
};
BOTW_CHECK_OFFSET(GdtManagerView, mParamBufferPtr, 0x70c);
BOTW_CHECK_OFFSET(GdtManagerView, mReadParamBufferPtr, 0x710);
BOTW_CHECK_OFFSET(GdtManagerView, mReadFlag, 0x714);
BOTW_CHECK_OFFSET(GdtManagerView, mBitFlags, 0x730);
BOTW_CHECK_OFFSET(GdtManagerView, mFlagHandleVersion, 0x740);

struct GuestSafeString {
    gptr<const char> mStringTop;
    gptr<const void> mVtable;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

#if BOTW_GUEST_LAYOUT
GdtManagerView* getGdtManager() {
    return botw::guest_to_host<gptr<GdtManagerView>>(kGdtMgrInstance)->get();
}

FlagHandle lookupFlagHandle(u32 array_offset, u32 str_guest_addr) {
    botw::GuestLocal<GuestSafeString> str;
    str->mStringTop = botw::guest_to_host<const char>(str_guest_addr);
    str->mVtable = botw::guest_to_host<const void>(kSafeStringVtable);
    GdtManagerView* gdm = getGdtManager();
    botw::abi::vcall<void>(str.ptr(), kSafeStringVtable, 2);
    const u32 hash = botw::abi::call<u32>(kCalcStringHash, str->mStringTop.get());
    u8* param_buf = static_cast<u8*>(gdm->mParamBufferPtr->get());
    const u32 idx = botw::abi::call<u32>(kFindFlagIdx, param_buf + array_offset, hash);
    return (gdm->mFlagHandleVersion.get() << 24) | idx;
}

void readF32Flag(FlagHandle handle, be<f32>* out) {
    GdtManagerView* gdm = getGdtManager();
    if ((gdm->mBitFlags.get() & kFlagHandleVersionBit) == 0) {
        if (handle != InvalidFlagHandle) {
            botw::abi::call<void>(kGetF32Value, gdm->mReadParamBufferPtr->get(), out, handle,
                                  static_cast<u32>(gdm->mReadFlag.get()));
        }
    } else if ((handle >> 24) == gdm->mFlagHandleVersion.get()) {
        botw::abi::call<void>(kGetF32Value, gdm->mReadParamBufferPtr->get(), out,
                              handle & 0x00ffffffu, static_cast<u32>(gdm->mReadFlag.get()));
    }
}

void readS32Flag(FlagHandle handle, be<s32>* out) {
    GdtManagerView* gdm = getGdtManager();
    if ((gdm->mBitFlags.get() & kFlagHandleVersionBit) == 0) {
        if (handle != InvalidFlagHandle) {
            botw::abi::call<void>(kGetS32Value, gdm->mReadParamBufferPtr->get(), out, handle,
                                  static_cast<u32>(gdm->mReadFlag.get()));
        }
    } else if ((handle >> 24) == gdm->mFlagHandleVersion.get()) {
        botw::abi::call<void>(kGetS32Value, gdm->mReadParamBufferPtr->get(), out,
                              handle & 0x00ffffffu, static_cast<u32>(gdm->mReadFlag.get()));
    }
}
#endif

} // namespace

void TimeMgr::callBloodMoonDemo() {
#if BOTW_GUEST_LAYOUT
    void* evt_mgr = botw::guest_to_host<gptr<void>>(kEventMgrInstance)->get();
    if (!evt_mgr)
        return;
    struct OrderParamBuf {
        u8 data[0x110];
    };
    botw::GuestLocal<OrderParamBuf> param;
    const char* name = botw::guest_to_host<const char>(0x10301868u);
    const char* entry = botw::guest_to_host<const char>(0x10301864u);
    botw::abi::call<void>(kEventOrderParamCtor, param.ptr(), name, name, entry);
    botw::abi::call<void>(kCallEvent, evt_mgr, param.ptr(), 0u, 0u);
    botw::abi::call<void>(kEventOrderParamDtor, param.ptr(), 2);
#endif
}

void TimeMgr::loadFlags() {
#if BOTW_GUEST_LAYOUT
    mTimeFlag = lookupFlagHandle(kF32FlagArrayOffset, 0x103018f0u);
    mNumberOfDaysFlag = lookupFlagHandle(kS32FlagArrayOffset, 0x103018f8u);
    mTimeDivisionFlag = lookupFlagHandle(kS32FlagArrayOffset, 0x10301908u);

    readF32Flag(mTimeFlag.get(), &mTime);
    readS32Flag(mNumberOfDaysFlag.get(), &mNumberOfDays);
    readS32Flag(mTimeDivisionFlag.get(), &mTimeDivision);

    mIsDaytimeFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x103019c4u);
    mIsNighttimeFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x103019d4u);
    mIsPlayedDemo103Flag = lookupFlagHandle(kBoolFlagArrayOffset, 0x103019e8u);
    mDemo997Flag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301930u);
    mFindDungeonActivatedFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x1030193cu);
    mIsMorningAFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301954u);
    mIsMorningBFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301964u);
    mIsNoonAFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x103019fcu);
    mIsNoonBFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301a08u);
    mIsEveningAFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301974u);
    mIsEveningBFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301984u);
    mIsNightAFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301918u);
    mIsNightBFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301924u);
    mWaterRelicRainStopFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301a14u);
    mIsGetPlayerStole2Flag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301a2cu);
    mBloodyDayFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301a40u);

    mBloodyMoonTimerFlag = lookupFlagHandle(kF32FlagArrayOffset, 0x10301a50u);
    readF32Flag(mBloodyMoonTimerFlag.get(), &mBloodMoonTimer);

    const FlagHandle reserve_flag = lookupFlagHandle(kS32FlagArrayOffset, 0x10301a64u);
    mBloodyEndReserveTimerFlag = reserve_flag;
    if (reserve_flag != InvalidFlagHandle)
        readS32Flag(reserve_flag, &mBloodyEndReserveTimer);

    botw::abi::call<void>(kAnimalMasterLoadFlags, &mAnimalMasterCtrl);

    mIsInHyruleCastleAreaFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301a80u);
    mLastBossGanonBeastGenerateFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301a98u);
    mWindRelicBattleStartFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301ab8u);
    mElectricRelicBattleFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301994u);
    mWaterRelicBattleTimeFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x10301ad0u);
    mBloodyMoonProhibitionFlag = lookupFlagHandle(kBoolFlagArrayOffset, 0x103019acu);
#endif
}

BOTW_EXPORT(0x0365f194, &TimeMgr::callBloodMoonDemo);
BOTW_EXPORT(0x03660e8c, &TimeMgr::loadFlags);

} // namespace ksys::world
