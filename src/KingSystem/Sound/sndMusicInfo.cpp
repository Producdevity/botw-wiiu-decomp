// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Sound/sndMusicInfo.h"

namespace ksys::snd {

EnvBgmParamPerType::EnvBgmParamPerType()
    : mBpm(110u, "Bpm", "", "", this, kMusicParamU32Vtable),
      mPart0FirstWaitCount(0u, "Part0FirstWaitCount", "", "", this, kMusicParamU32Vtable),
      mPart1FirstWaitCount(1u, "Part1FirstWaitCount", "", "", this, kMusicParamU32Vtable),
      mPart2FirstWaitCount(15u, "Part2FirstWaitCount", "", "", this, kMusicParamU32Vtable),
      mPart3FirstWaitCount(30u, "Part3FirstWaitCount", "", "", this, kMusicParamU32Vtable) {}

EnvBgmInfo::EnvBgmInfo()
    : mEnableWaitSec(20.0f, "EnableWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mDistanceOfCheckingActiveEnemy(70, "DistanceOfCheckingActiveEnemy", "", "", &mData,
                                     kMusicParamS32Vtable),
      mTimeDay(5.0f, "TimeDay", "", "", &mData, kMusicParamF32Vtable),
      mTimeNight(20.0f, "TimeNight", "", "", &mData, kMusicParamF32Vtable),
      mConstVolume(1.0f, 1.0f, "ConstVolume", 0x102dc398u, "ConstVolume", 0x102dc1e8u,
                   "Min=0.f,Max=1.f", &mHeader),
      mConstPan(0.0f, 0.0f, "ConstPan", 0x102dc3b4u, "ConstPan", 0x102dc3c4u, "Min=-1.f,Max=1.f",
                &mHeader),
      mMasterBeatBase(12u, "MasterBeatBase", "", "", &mData, kMusicParamU32Vtable),
      mMasterBeatRate(1, 4, "MasterBeatRate", 0x102dc1e0u, "Rate", 0x102dc204u, "Min=1,Max=4",
                      &mHeader),
      mPart0Volume(0.5f, 1.0f, "Part0Volume", 0x102dc418u, "Volume", 0x102dc1e8u, "Min=0.f,Max=1.f",
                   &mHeader),
      mPart0Pan(-0.95f, 0.95f, "Part0Pan", 0x102dc2dcu, "Pan", 0x102dc3c4u, "Min=-1.f,Max=1.f",
                &mHeader),
      mPart1SegmentAWaitCountBase(25u, "Part1SegmentAWaitCountBase", "", "", &mData,
                                  kMusicParamU32Vtable),
      mPart1SegmentAWaitCountRate(1u, 4u, "Part1SegmentAWaitCountRate", 0x102dc1e0u, "Rate",
                                  0x102dc484u, "Min=1,Max=10", &mHeader),
      mPart1SegmentBWaitCountBase(15u, "Part1SegmentBWaitCountBase", "", "", &mData,
                                  kMusicParamU32Vtable),
      mPart1SegmentBWaitCountRate(1u, 5u, "Part1SegmentBWaitCountRate", 0x102dc1e0u, "Rate",
                                  0x102dc484u, "Min=1,Max=10", &mHeader),
      mPart1SegmentCWaitCountBase(20u, "Part1SegmentCWaitCountBase", "", "", &mData,
                                  kMusicParamU32Vtable),
      mPart1SegmentCWaitCountRate(1u, 5u, "Part1SegmentCWaitCountRate", 0x102dc1e0u, "Rate",
                                  0x102dc484u, "Min=1,Max=10", &mHeader),
      mPart1Volume(0.5f, 1.0f, "Part1Volume", 0x102dc418u, "Volume", 0x102dc1e8u, "Min=0.f,Max=1.f",
                   &mHeader),
      mPart1Pan(-0.4f, 0.4f, "Part1Pan", 0x102dc2dcu, "Pan", 0x102dc3c4u, "Min=-1.f,Max=1.f",
                &mHeader),
      mPart2WaitCountBase(40u, "Part2WaitCountBase", "", "", &mData, kMusicParamU32Vtable),
      mPart2WaitCountRate(1u, 3u, "Part2WaitCountRate", 0x102dc1e0u, "Rate", 0x102dc484u,
                          "Min=1,Max=10", &mHeader),
      mPart2Volume(0.4f, 1.0f, "Part2Volume", 0x102dc304u, "Volume", 0x102dc1e8u, "Min=0.f,Max=1.f",
                   &mHeader),
      mPart3WaitCountBase(50u, "Part3WaitCountBase", "", "", &mData, kMusicParamU32Vtable),
      mPart3WaitCountRate(1u, 4u, "Part3WaitCountRate", 0x102dc1e0u, "Rate", 0x102dc484u,
                          "Min=1,Max=10", &mHeader),
      mPart3Volume(0.4f, 1.0f, "Part3Volume", 0x102dc304u, "Volume", 0x102dc1e8u, "Min=0.f,Max=1.f",
                   &mHeader),
      mPart3Pan(-1.0f, 1.0f, "Part3Pan", 0x102dc2dcu, "Pan", 0x102dc3c4u, "Min=-1.f,Max=1.f",
                &mHeader) {}

HorseBgmInfo::HorseBgmInfo()
    : mTimeDay(5.0f, "TimeDay", "", "", &mData, kMusicParamF32Vtable),
      mTimeNight(20.0f, "TimeNight", "", "", &mData, kMusicParamF32Vtable),
      mPlayWaitSec(5.0f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeInSec(14.0f, "FadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mMinVolume(0.0f, "MinVolume", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutWaitSec(3.0f, "FadeOutWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(8.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mPlayingSecUseOutro(18.0f, "PlayingSecUseOutro", "", "", &mData, kMusicParamF32Vtable),
      mIgnoreRequestSec(50.0f, "IgnoreRequestSec", "", "", &mData, kMusicParamF32Vtable) {}

void HorseBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

TemperatureBgmInfo::ParamPerType::ParamPerType()
    : mTemperatureThreshold(30.0f, "TemperatureThreshold", "", "", this, kMusicParamF32Vtable),
      mFadeOutSec(2.0f, "FadeOutSec", "", "", this, kMusicParamF32Vtable),
      mCancelFadeSec(0.5f, "CancelFadeSec", "", "", this, kMusicParamF32Vtable) {}

SpotBgmInfo::SpotBgmInfo()
    : mTimeDay(3.5f, "TimeDay", "", "", &mData, kMusicParamF32Vtable),
      mTimeNight(20.0f, "TimeNight", "", "", &mData, kMusicParamF32Vtable),
      mFilterOnFadeSec(8.0f, "FilterOnFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mFilterOffFadeSec(5.0f, "FilterOffFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mFilterValueLo(0.65f, "FilterValueLo", "", "", &mData, kMusicParamF32Vtable),
      mFilterValueHi(0.65f, "FilterValueHi", "", "", &mData, kMusicParamF32Vtable),
      mSubTrackNearDistance(10.0f, "SubTrackNearDistance", "", "", &mData, kMusicParamF32Vtable),
      mSubTrackFarDistance(30.0f, "SubTrackFarDistance", "", "", &mData, kMusicParamF32Vtable),
      mSubTrackVolumeMaxDelta(1.0f, "SubTrackVolumeMaxDelta", "", "", &mData, kMusicParamF32Vtable),
      mAllowFadeInSec(1.0f, "AllowFadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mAllowFadeOutSec(3.0f, "AllowFadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(3.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mCullingYFadeOutSec(3.0f, "CullingYFadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mCullingYFadeInSec(1.0f, "CullingYFadeInSec", "", "", &mData, kMusicParamF32Vtable) {}

void SpotBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

MazeForestBgmInfo::MazeForestBgmInfo()
    : mPlayWaitSec(3.0f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeInSec(5.0f, "FadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(9.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mVolumeNormal(0.34f, "VolumeNormal", "", "", &mData, kMusicParamF32Vtable),
      mLostBoostSec(1.5f, "LostBoostSec", "", "", &mData, kMusicParamF32Vtable),
      mLostBoostCancelSec(2.0f, "LostBoostCancelSec", "", "", &mData, kMusicParamF32Vtable) {}

void MazeForestBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

CastleBgmInfo::CastleBgmInfo()
    : mFadeOutWaitSec(3.0f, "FadeOutWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(8.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mToIndoorWaitSec(3.0f, "ToIndoorWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mToIndoorFadeSec(5.0f, "ToIndoorFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mToOutdoorFadeSec(5.0f, "ToOutdoorFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mBattleWaitSec(1.0f, "BattleWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mBattleFadeInSec(5.0f, "BattleFadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mBattleFadeOutSec(5.0f, "BattleFadeOutSec", "", "", &mData, kMusicParamF32Vtable) {}

void CastleBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

BigMazeBgmInfo::BigMazeBgmInfo()
    : mPlayWaitSec(3.0f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeInSec(5.0f, "FadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(10.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable) {}

void BigMazeBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

AnimalMasterBgmInfo::AnimalMasterBgmInfo()
    : mPlayWaitSec(2.0f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeInSec(5.0f, "FadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(6.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable) {}

void AnimalMasterBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

FieldBattleBgmInfo::FieldBattleBgmInfo()
    : mBpm(130u, "Bpm", "", "", &mData, kMusicParamU32Vtable),
      mPlayWaitSec(1.0f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeInSec(5.0f, "FadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(5.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mFeelPlayingSec(3.0f, "FeelPlayingSec", "", "", &mData, kMusicParamF32Vtable),
      mEasy1_OddsByKey0(40.0f, "Easy1_OddsByKey0", "", "", &mData, kMusicParamF32Vtable),
      mEasy1_OddsByKey1(30.0f, "Easy1_OddsByKey1", "", "", &mData, kMusicParamF32Vtable),
      mEasy1R_OddsBySameKey(20.0f, "Easy1R_OddsBySameKey", "", "", &mData, kMusicParamF32Vtable),
      mEasy5_OddsBySameKey(40.0f, "Easy5_OddsBySameKey", "", "", &mData, kMusicParamF32Vtable),
      mMiddle0_OddsBySameKey(40.0f, "Middle0_OddsBySameKey", "", "", &mData, kMusicParamF32Vtable),
      mHard0_OddsBySameKey(100.0f, "Hard0_OddsBySameKey", "", "", &mData, kMusicParamF32Vtable),
      mHard1_OddsBySameKey(40.0f, "Hard1_OddsBySameKey", "", "", &mData, kMusicParamF32Vtable),
      mHard1F_OddsBySameKey(20.0f, "Hard1F_OddsBySameKey", "", "", &mData, kMusicParamF32Vtable),
      mOddsByKeySubId0(50.0f, "OddsByKeySubId0", "", "", &mData, kMusicParamF32Vtable),
      mTension_SkipEasy2(25, "Tension_SkipEasy2", "", "", &mData, kMusicParamS32Vtable),
      mTension_SkipEasy5(50, "Tension_SkipEasy5", "", "", &mData, kMusicParamS32Vtable),
      mTension_SkipMiddle1(70, "Tension_SkipMiddle1", "", "", &mData, kMusicParamS32Vtable),
      mTension_SkipHard(39, "Tension_SkipHard", "", "", &mData, kMusicParamS32Vtable),
      mReserveHitWaitBeat(1u, "ReserveHitWaitBeat", "", "", &mData, kMusicParamU32Vtable),
      mHitChainGridThreshold(18u, "HitChainGridThreshold", "", "", &mData, kMusicParamU32Vtable),
      mIgnoreReserveHitGrid_Chain0(3u, "IgnoreReserveHitGrid_Chain0", "", "", &mData,
                                   kMusicParamU32Vtable),
      mIgnoreReserveHitGrid_Chain1(2u, "IgnoreReserveHitGrid_Chain1", "", "", &mData,
                                   kMusicParamU32Vtable),
      mIgnoreReserveHitGrid_Chain2(5u, "IgnoreReserveHitGrid_Chain2", "", "", &mData,
                                   kMusicParamU32Vtable),
      mStopMainBgmWaitBeat(0, "StopMainBgmWaitBeat", "", "", &mData, kMusicParamS32Vtable),
      mReserveOutroWaitBeat(0u, "ReserveOutroWaitBeat", "", "", &mData, kMusicParamU32Vtable) {}

void FieldBattleBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

BossBgmInfo::BossBgmInfo()
    : mPlayWaitSec(2.0f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(5.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mOutroWaitSec(0.0f, "OutroWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mChangeTypeFadeOutSec(4.0f, "ChangeTypeFadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mFeelPlayingSec(3.0f, "FeelPlayingSec", "", "", &mData, kMusicParamF32Vtable) {}

void BossBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

SandwormBgmInfo::SandwormBgmInfo()
    : mAngryStartFadeSec(1.0f, "AngryStartFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mAngryEndFadeSec(1.0f, "AngryEndFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mChanceStartWaitSec(0.5f, "ChanceStartWaitSec", "", "", &mData, kMusicParamF32Vtable) {}

AssassinSeniorBgmInfo::AssassinSeniorBgmInfo()
    : mFadeOutSec(5.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mToDemoFadeSec(0.5f, "ToDemoFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mToBattleFadeSec(0.5f, "ToBattleFadeSec", "", "", &mData, kMusicParamF32Vtable),
      mFeelPlayingSec(0.4f, "FeelPlayingSec", "", "", &mData, kMusicParamF32Vtable) {}

void AssassinSeniorBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

GuardianBgmInfo::GuardianBgmInfo()
    : mPlayWaitSec(0.35f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutWaitSec(3.0f, "FadeOutWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(5.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mFeelPlayingSec(0.4f, "FeelPlayingSec", "", "", &mData, kMusicParamF32Vtable),
      mDamageThresholdHitReserve(100, "DamageThresholdHitReserve", "", "", &mData,
                                 kMusicParamS32Vtable),
      mCancelHitSec(1.8f, "CancelHitSec", "", "", &mData, kMusicParamF32Vtable),
      mIgnoreReserveCountDownSec(3.9f, "IgnoreReserveCountDownSec", "", "", &mData,
                                 kMusicParamF32Vtable),
      mMarkerIdHitSectionB(39u, "MarkerIdHitSectionB", "", "", &mData, kMusicParamU32Vtable),
      mMarkerIdHitSectionC(54u, "MarkerIdHitSectionC", "", "", &mData, kMusicParamU32Vtable),
      mMarkerIdHitSectionA(61u, "MarkerIdHitSectionA", "", "", &mData, kMusicParamU32Vtable),
      mMarkerCallbackOffsetSample(-2850, "MarkerCallbackOffsetSample", "", "", &mData,
                                  kMusicParamS32Vtable) {}

void GuardianBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

GuardianFixedBgmInfo::GuardianFixedBgmInfo()
    : mPlayWaitSec(0.35f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(5.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeWaitSec(1.0f, "FadeWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFeelPlayingSec(0.4f, "FeelPlayingSec", "", "", &mData, kMusicParamF32Vtable) {}

void GuardianFixedBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

DragonBgmInfo::ParamPerType::ParamPerType()
    : mDistanceThreshold(200.0f, "DistanceThreshold", "", "", this, kMusicParamF32Vtable),
      mPlayWaitSec(1.0f, "PlayWaitSec", "", "", this, kMusicParamF32Vtable),
      mFadeInSec(6.0f, "FadeInSec", "", "", this, kMusicParamF32Vtable),
      mFadeWaitSec(3.0f, "FadeWaitSec", "", "", this, kMusicParamF32Vtable),
      mFadeOutSec(8.0f, "FadeOutSec", "", "", this, kMusicParamF32Vtable) {}

EventBgmRemainsElecBattleInfo::EventBgmRemainsElecBattleInfo()
    : mMinVolumeOutStorm(0.2f, "MinVolumeOutStorm", "", "", &mData, kMusicParamF32Vtable),
      mFadeInSecOutStorm(3.0f, "FadeInSecOutStorm", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSecOutStorm(3.0f, "FadeOutSecOutStorm", "", "", &mData, kMusicParamF32Vtable),
      mMinVolumeWakeBoarding(0.0f, "MinVolumeWakeBoarding", "", "", &mData, kMusicParamF32Vtable),
      mFadeInSecWakeBoarding(0.1f, "FadeInSecWakeBoarding", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSecWakeBoarding(0.1f, "FadeOutSecWakeBoarding", "", "", &mData,
                              kMusicParamF32Vtable) {}

void EventBgmRemainsElecBattleInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

EventBgmRemainsFireBattleInfo::EventBgmRemainsFireBattleInfo()
    : mFoundFadeOutSec(0.1f, "FoundFadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mFoundWaitSec(2.0f, "FoundWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFoundAgainWaitSec(1.0f, "FoundAgainWaitSec", "", "", &mData, kMusicParamF32Vtable) {}

void EventBgmRemainsFireBattleInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

DungeonNormalBgmInfo::PartChangeOdds::PartChangeOdds()
    : mOdds_1To1(50.0f, "Odds_1To1", "", "", this, kMusicParamF32Vtable),
      mOdds_2To1(50.0f, "Odds_2To1", "", "", this, kMusicParamF32Vtable),
      mOdds_2To2(50.0f, "Odds_2To2", "", "", this, kMusicParamF32Vtable),
      mOdds_3To2(50.0f, "Odds_3To2", "", "", this, kMusicParamF32Vtable),
      mOdds_3To3(50.0f, "Odds_3To3", "", "", this, kMusicParamF32Vtable),
      mOdds_4To3(50.0f, "Odds_4To3", "", "", this, kMusicParamF32Vtable) {}

DungeonNormalBgmInfo::DungeonNormalBgmInfo()
    : mLoopNumForOddsId2(10u, "LoopNumForOddsId2", "", "", &mData, kMusicParamU32Vtable),
      mLoopNumForOddsId3(20u, "LoopNumForOddsId3", "", "", &mData, kMusicParamU32Vtable),
      mMaxPartChainThreshold(4u, "MaxPartChainThreshold", "", "", &mData, kMusicParamU32Vtable),
      mOdds_FirstArp(50.0f, "Odds_FirstArp", "", "", &mData, kMusicParamF32Vtable),
      mTitleDelaySec(0.0f, "TitleDelaySec", "", "", &mData, kMusicParamF32Vtable) {
    mPartChangeOdds.mSize = 0;
    mPartChangeOdds.mBuffer = nullptr;
}

void DungeonNormalBgmInfo::init(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    constexpr s32 kNumOdds = 3;
    constexpr u32 kAddList = 0x03ad41f4u;
    constexpr u32 kAddObj = 0x03ad425cu;
    constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
    constexpr u32 kPartChangeOddsCtor = 0x035432f4u;
    constexpr u32 kFormatFixedStr32Ctor = 0x035466f4u;

    botw::GuestLocal<sead::SafeString> list_name(sead::SafeString::fromGuestAddr(0x102de858u));
    botw::abi::call<void>(kAddList, this, &mHeader, list_name.ptr());

    sead::Heap* alloc_heap = heap;
    if (!alloc_heap) {
        auto* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
        alloc_heap = botw::abi::call<sead::Heap*>(kGetCurrentHeap, heap_mgr);
    }

    const u32 vtbl_addr = static_cast<u32>(
        *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(alloc_heap) + 0x0c));
    const u32 try_alloc_fn =
        static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl_addr + 0x34u));
    auto* buf = botw::abi::call<PartChangeOdds*>(
        try_alloc_fn, alloc_heap, static_cast<u32>(kNumOdds * sizeof(PartChangeOdds)), 4u);
    if (buf) {
        for (s32 i = 0; i < kNumOdds; ++i) {
            PartChangeOdds* elem = buf + i;
            if (elem)
                botw::abi::call<PartChangeOdds*>(kPartChangeOddsCtor, elem);
        }
        mPartChangeOdds.mBuffer = buf;
        mPartChangeOdds.mSize = kNumOdds;
    }

    for (s32 i = 0; i < kNumOdds; ++i) {
        PartChangeOdds* base = mPartChangeOdds.mBuffer.get();
        PartChangeOdds* elem =
            static_cast<u32>(i) < static_cast<u32>(mPartChangeOdds.mSize) ? base + i : base;
        botw::GuestLocal<sead::FixedSafeString<32>> name(sead::SafeString::NoInitTag{});
        auto* formatted = botw::abi::call<sead::SafeString*>(
            kFormatFixedStr32Ctor, name.ptr(), botw::guest_to_host<const char>(0x102de864u), i);
        botw::abi::call<void>(kAddObj, &mHeader, elem, formatted);
    }

    applySoundResource();
#else
    (void)heap;
#endif
}

DungeonRewardBgmInfo::DungeonRewardBgmInfo()
    : mOddsPlayableString(50.0f, "OddsPlayableString", "", "", &mData, kMusicParamF32Vtable),
      mTitleDelaySec(0.0f, "TitleDelaySec", "", "", &mData, kMusicParamF32Vtable) {}

void DungeonRewardBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

DungeonBattleBgmInfo::DungeonBattleBgmInfo()
    : mPlayWaitSec(1.0f, "PlayWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(5.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mVolumeNormal(3.0f, "VolumeNormal", "", "", &mData, kMusicParamF32Vtable) {}

void DungeonBattleBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

RemainsNormalBgmInfo::RemainsNormalBgmInfo()
    : mFadeOutSecA(2.0f, "FadeOutSecA", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSecB(0.0f, "FadeOutSecB", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSecZ(2.0f, "FadeOutSecZ", "", "", &mData, kMusicParamF32Vtable),
      mCrossFadeSec(1.0f, "CrossFadeSec", "", "", &mData, kMusicParamF32Vtable) {}

void RemainsNormalBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

GanonGrudgeBattleBgmInfo::GanonGrudgeBattleBgmInfo()
    : mFadeInSec(1.0f, "FadeInSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(2.0f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable),
      mFeelPlayingSec(0.4f, "FeelPlayingSec", "", "", &mData, kMusicParamF32Vtable) {}

void GanonGrudgeBattleBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

TutorialDungeonBattleBgmInfo::TutorialDungeonBattleBgmInfo()
    : mTransitionDelaySec(0.46f, "TransitionDelaySec", "", "", &mData, kMusicParamF32Vtable),
      mOutroDelaySec(0.0f, "OutroDelaySec", "", "", &mData, kMusicParamF32Vtable) {}

void TutorialDungeonBattleBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

GanonBeastBgmInfo::GanonBeastBgmInfo()
    : mStartDelaySec(0.5f, "StartDelaySec", "", "", &mData, kMusicParamF32Vtable),
      mRetryDelaySec(0.5f, "RetryDelaySec", "", "", &mData, kMusicParamF32Vtable),
      m1To2TransitionDelaySec(1.0f, "1To2TransitionDelaySec", "", "", &mData, kMusicParamF32Vtable),
      m2To3TransitionDelaySec(1.0f, "2To3TransitionDelaySec", "", "", &mData, kMusicParamF32Vtable),
      mFadeOutSec(0.25f, "FadeOutSec", "", "", &mData, kMusicParamF32Vtable) {}

void GanonBeastBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

FinalTrialBossBattleBgmInfo::FinalTrialBossBattleBgmInfo()
    : mTransformDemoWaitSec(1.0f, "TransformDemoWaitSec", "", "", &mData, kMusicParamF32Vtable),
      mFadeSecToTransformDemo(1.0f, "FadeSecToTransformDemo", "", "", &mData, kMusicParamF32Vtable),
      mCurveTypeToTransformDemo(1u, "CurveTypeToTransformDemo", "", "", &mData,
                                kMusicParamU32Vtable),
      mFadeSecFromTransformDemo(1.0f, "FadeSecFromTransformDemo", "", "", &mData,
                                kMusicParamF32Vtable),
      mCurveTypeFromTransformDemo(1u, "CurveTypeFromTransformDemo", "", "", &mData,
                                  kMusicParamU32Vtable),
      mFadeSecLevel3To4(1.0f, "FadeSecLevel3To4", "", "", &mData, kMusicParamF32Vtable),
      mCurveTypeLevel3To4(1u, "CurveTypeLevel3To4", "", "", &mData, kMusicParamU32Vtable),
      mStopFadeSec(1.0f, "StopFadeSec", "", "", &mData, kMusicParamF32Vtable) {}

void FinalTrialBossBattleBgmInfo::init(sead::Heap*) { initSimpleMusicInfo(this, &mData); }

EnvPaletteReactiveBgmInfo::ParamPerType::ParamPerType()
    : mPlayWaitSec(2.0f, "PlayWaitSec", "", "", this, kMusicParamF32Vtable),
      mFadeInSec(5.0f, "FadeInSec", "", "", this, kMusicParamF32Vtable),
      mFadeOutSec(3.0f, "FadeOutSec", "", "", this, kMusicParamF32Vtable) {}

namespace {

[[maybe_unused]] void destroyMusicSafeString(sead::SafeString* self, u32 flags) {
    if (self && (flags & 1u) != 0u)
        botw::abi::tail_call<void>(agl::utl::kOperatorDelete, self);
}

[[maybe_unused]] sead::SafeString* constructMusicSafeString(sead::SafeString* self,
                                                            const char* str) {
    if (!self) {
        self = botw::abi::call<sead::SafeString*>(agl::utl::kOperatorNew,
                                                  static_cast<u32>(sizeof(sead::SafeString)));
        if (!self)
            return nullptr;
    }
    self->mStringTop = str;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    return self;
}

template <typename T, u32 VtableAddr>
agl::utl::Parameter<T>*
constructMusicParam(agl::utl::Parameter<T>* self, const be<T>* value, const sead::SafeString* name,
                    const sead::SafeString* label, const sead::SafeString* meta,
                    agl::utl::IParameterObj* obj) {
    if (!self) {
        self = botw::abi::call<agl::utl::Parameter<T>*>(
            agl::utl::kOperatorNew, static_cast<u32>(sizeof(agl::utl::Parameter<T>)));
        if (!self)
            return nullptr;
    }
    self->constructBase(VtableAddr);
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue = static_cast<T>(*value);
    return self;
}

template <typename T, u32 ObjVtable, u32 ParamVtable>
[[maybe_unused]] MusicMinMax<T, ObjVtable, ParamVtable>*
constructMusicMinMax(MusicMinMax<T, ObjVtable, ParamVtable>* self, T min_val, T max_val,
                     const sead::SafeString* name, const sead::SafeString* label,
                     const sead::SafeString* meta, agl::utl::IParameterList* parent) {
    if (!self) {
        self = botw::abi::call<MusicMinMax<T, ObjVtable, ParamVtable>*>(
            agl::utl::kOperatorNew,
            static_cast<u32>(sizeof(MusicMinMax<T, ObjVtable, ParamVtable>)));
        if (!self)
            return nullptr;
    }
    new (self)
        MusicMinMax<T, ObjVtable, ParamVtable>(min_val, max_val, *name, *label, *meta, parent);
    return self;
}

} // namespace

BOTW_EXPORT(0x03545be8, &destroyMusicSafeString);
BOTW_EXPORT(0x03545bfc, &constructMusicSafeString);
BOTW_EXPORT(0x03546898, &constructMusicParam<s32, kMusicParamS32Vtable>);
BOTW_EXPORT(0x03546964, &constructMusicParam<u32, kMusicParamU32Vtable>);
BOTW_EXPORT(0x03546e54, &constructMusicMinMax<u32, 0x102dbc9cu, kMusicParamU32Vtable>);
BOTW_EXPORT(0x03547254, &constructMusicMinMax<f32, 0x102dbd2cu, kMusicParamF32Vtable>);

BOTW_EXPORT(0x0353bfac, &constructMusicInfo<EnvBgmInfo, 0x102df150u>);
BOTW_EXPORT(0x0353da54, &constructMusicParamObj<EnvBgmParamPerType, 0x102dbde4u>);
BOTW_EXPORT(0x0353e0a8, &constructMusicInfo<HorseBgmInfo, 0x102df1c0u>);
BOTW_EXPORT(0x0353e5a8, &HorseBgmInfo::init);
BOTW_EXPORT(0x0353e630, &constructMusicInfo<TemperatureBgmInfo, 0x102df230u>);
BOTW_EXPORT(0x0353e72c, &constructMusicParamObj<TemperatureBgmInfo::ParamPerType, 0x102dbe2cu>);
BOTW_EXPORT(0x0353ecb4, &constructMusicInfo<SpotBgmInfo, 0x102df2a0u>);
BOTW_EXPORT(0x0353f3e0, &SpotBgmInfo::init);
BOTW_EXPORT(0x0353f468, &constructMusicInfo<MazeForestBgmInfo, 0x102df310u>);
BOTW_EXPORT(0x0353f7f4, &MazeForestBgmInfo::init);
BOTW_EXPORT(0x0353f87c, &constructMusicInfo<CastleBgmInfo, 0x102df380u>);
BOTW_EXPORT(0x0353fccc, &CastleBgmInfo::init);
BOTW_EXPORT(0x0353fd54, &constructMusicInfo<BigMazeBgmInfo, 0x102df3f0u>);
BOTW_EXPORT(0x0353ff84, &BigMazeBgmInfo::init);
BOTW_EXPORT(0x0354000c, &constructMusicInfo<AnimalMasterBgmInfo, 0x102df460u>);
BOTW_EXPORT(0x0354023c, &AnimalMasterBgmInfo::init);
BOTW_EXPORT(0x035402c4, &constructMusicInfo<FieldBattleBgmInfo, 0x102df4d0u>);
BOTW_EXPORT(0x03540f00, &FieldBattleBgmInfo::init);
BOTW_EXPORT(0x03540f88, &constructMusicInfo<BossBgmInfo, 0x102df540u>);
BOTW_EXPORT(0x03541290, &BossBgmInfo::init);
BOTW_EXPORT(0x03541318, &constructMusicInfo<SandwormBgmInfo, 0x102dbe74u>);
BOTW_EXPORT(0x035414e4, &constructMusicInfo<AssassinSeniorBgmInfo, 0x102df5b0u>);
BOTW_EXPORT(0x0354178c, &AssassinSeniorBgmInfo::init);
BOTW_EXPORT(0x03541814, &constructMusicInfo<GuardianBgmInfo, 0x102df620u>);
BOTW_EXPORT(0x03541dd8, &GuardianBgmInfo::init);
BOTW_EXPORT(0x03541e60, &constructMusicInfo<GuardianFixedBgmInfo, 0x102df690u>);
BOTW_EXPORT(0x035420f8, &GuardianFixedBgmInfo::init);
BOTW_EXPORT(0x03542180, &constructMusicInfo<DragonBgmInfo, 0x102df700u>);
BOTW_EXPORT(0x0354227c, &constructMusicParamObj<DragonBgmInfo::ParamPerType, 0x102dbee4u>);
BOTW_EXPORT(0x035428ec, &constructMusicInfo<EventBgmRemainsElecBattleInfo, 0x102df770u>);
BOTW_EXPORT(0x03542c68, &EventBgmRemainsElecBattleInfo::init);
BOTW_EXPORT(0x03542cf0, &constructMusicInfo<EventBgmRemainsFireBattleInfo, 0x102df7e0u>);
BOTW_EXPORT(0x03542f24, &EventBgmRemainsFireBattleInfo::init);
BOTW_EXPORT(0x03542fac, &constructMusicInfo<DungeonNormalBgmInfo, 0x102df850u>);
BOTW_EXPORT(0x035432f4, &constructMusicParamObj<DungeonNormalBgmInfo::PartChangeOdds, 0x102dbf2cu>);
BOTW_EXPORT(0x035435d8, &DungeonNormalBgmInfo::init);
BOTW_EXPORT(0x03543744, &constructMusicInfo<DungeonRewardBgmInfo, 0x102df8c0u>);
BOTW_EXPORT(0x03543920, &DungeonRewardBgmInfo::init);
BOTW_EXPORT(0x035439a8, &constructMusicInfo<DungeonBattleBgmInfo, 0x102df930u>);
BOTW_EXPORT(0x03543bdc, &DungeonBattleBgmInfo::init);
BOTW_EXPORT(0x03543c64, &constructMusicInfo<RemainsNormalBgmInfo, 0x102df9a0u>);
BOTW_EXPORT(0x03543f0c, &RemainsNormalBgmInfo::init);
BOTW_EXPORT(0x03543f94, &constructMusicInfo<GanonGrudgeBattleBgmInfo, 0x102dfa10u>);
BOTW_EXPORT(0x035441bc, &GanonGrudgeBattleBgmInfo::init);
BOTW_EXPORT(0x03544244, &constructMusicInfo<TutorialDungeonBattleBgmInfo, 0x102dfa80u>);
BOTW_EXPORT(0x03544400, &TutorialDungeonBattleBgmInfo::init);
BOTW_EXPORT(0x03544488, &constructMusicInfo<GanonBeastBgmInfo, 0x102dfaf0u>);
BOTW_EXPORT(0x03544798, &GanonBeastBgmInfo::init);
BOTW_EXPORT(0x03544820, &constructMusicInfo<FinalTrialBossBattleBgmInfo, 0x102dfb60u>);
BOTW_EXPORT(0x03544c98, &FinalTrialBossBattleBgmInfo::init);
BOTW_EXPORT(0x03544d44, &constructMusicInfo<EnvPaletteReactiveBgmInfo, 0x102dfbd0u>);
BOTW_EXPORT(0x03544e40,
            &constructMusicParamObj<EnvPaletteReactiveBgmInfo::ParamPerType, 0x102dbf74u>);

} // namespace ksys::snd
