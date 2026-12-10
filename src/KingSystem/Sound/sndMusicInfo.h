// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "container/seadBuffer.h"
#include "utility/aglParameterIO.h"

namespace sead {
class Heap;
class DirectResource {
  public:
    BOTW_PAD(0x00, 0x04);
    gptr<void> mRawData;
};
} // namespace sead

namespace ksys::snd {

static constexpr u32 kMusicInfoVtable = 0x102dbd74u;
static constexpr u32 kMusicInfoLoadMusic = 0x0353bba8u;
static constexpr u32 kMusicParamS32Vtable = 0x102dbaecu;
static constexpr u32 kMusicParamU32Vtable = 0x102dbb7cu;
static constexpr u32 kMusicParamF32Vtable = 0x102dbc0cu;

class MusicInfo : public agl::utl::IParameterIO {
  public:
    MusicInfo() {
        botw::GuestLocal<sead::SafeString> type(botw::guest_rodata_cstr("mscinfo"));
        constructIO(*type, 0u);
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(kMusicInfoVtable);
#endif
        mBgmTypeName.mStringTop = botw::guest_rodata_cstr("");
#if BOTW_GUEST_LAYOUT
        mBgmTypeName.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    }

    void applySoundResource() {
#if BOTW_GUEST_LAYOUT
        auto* sound = botw::abi::call<sead::DirectResource*>(kMusicInfoLoadMusic, this);
        if (sound) {
            botw::GuestLocal<agl::utl::ResParameterArchive> archive;
            botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(),
                                  static_cast<void*>(sound->mRawData));
            botw::GuestLocal<agl::utl::ResParameterArchive> archive_copy;
            archive_copy->mData = archive->mData;
            applyResParameterArchiveVirtual(*archive_copy);
        }
#endif
    }

    sead::SafeString mBgmTypeName;
};
BOTW_CHECK_SIZE(MusicInfo, 0x194);

template <typename T, u32 VtableAddr> T* constructMusicInfo(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T();
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    return self;
}

template <typename T, u32 VtableAddr> T* constructMusicParamObj(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T();
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    return self;
}

inline void initSimpleMusicInfo(MusicInfo* self, agl::utl::IParameterObj* data) {
    botw::GuestLocal<sead::SafeString> name(botw::guest_rodata_cstr("MusicParam"));
    self->addObj(data, *name);
    self->applySoundResource();
}

struct MusicParamObj : public agl::utl::IParameterObj {
    MusicParamObj() {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(agl::utl::kIParameterObjCtor, this);
#endif
    }
};
BOTW_CHECK_SIZE(MusicParamObj, 0x1c);

template <s32 N, u32 TmpVtbl, u32 FinalVtbl>
struct MusicFixedStr : public sead::FixedSafeString<N> {
    explicit MusicFixedStr(const sead::SafeString& src)
        : sead::FixedSafeString<N>(sead::SafeString::NoInitTag{}) {
        initFrom(src);
    }

    explicit MusicFixedStr(u32 src_rodata_addr, const char* fallback_cstr)
        : sead::FixedSafeString<N>(sead::SafeString::NoInitTag{}) {
#if BOTW_GUEST_LAYOUT
        (void)fallback_cstr;
        botw::GuestLocal<sead::SafeString> ss(botw::guest_to_host<const char>(src_rodata_addr));
#else
        (void)src_rodata_addr;
        botw::GuestLocal<sead::SafeString> ss(fallback_cstr);
#endif
        initFrom(*ss);
    }

    void initFrom(const sead::SafeString& src) {
#if BOTW_GUEST_LAYOUT
        this->mStringTop = this->mBuffer;
        this->mVtable = gptr<const void>::from_raw(0x10263950u);
        this->mBufferSize = N;
        botw::abi::call<void>(0x030b0fbcu, this);
        this->mVtable = gptr<const void>::from_raw(TmpVtbl);
        u32 assure_fn = *botw::guest_to_host<be<u32>>(src.mVtable.raw() + 0x1cu);
        botw::abi::call<void>(assure_fn, &src);
        const char* src_top = src.cstr();
        char* dst_top = const_cast<char*>(this->cstr());
        if (dst_top != src_top) {
            u32 assure_fn2 = *botw::guest_to_host<be<u32>>(src.mVtable.raw() + 0x1cu);
            botw::abi::call<void>(assure_fn2, &src);
            const char* s = src.cstr();
            const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
            s32 len = 0;
            if (static_cast<u8>(*s) != nul) {
                while (true) {
                    ++len;
                    if (len > 0x80000) {
                        len = 0;
                        break;
                    }
                    ++s;
                    if (static_cast<u8>(*s) == nul)
                        break;
                }
            }
            const s32 buf_size = static_cast<s32>(this->mBufferSize);
            if (len >= buf_size)
                len = buf_size - 1;
            botw::abi::call<void>(0x04004fd0u, dst_top, src_top, static_cast<u32>(len), 0u);
            dst_top[len] = static_cast<char>(nul);
        }
        this->mVtable = gptr<const void>::from_raw(FinalVtbl);
#else
        (void)src;
#endif
    }
};

template <typename T, u32 ParamVtable> struct MusicMinMaxParam : public agl::utl::Parameter<T> {
    MusicMinMaxParam(T val, const char* name, const char* label, const sead::SafeString& meta,
                     agl::utl::IParameterObj* obj)
        : agl::utl::Parameter<T>(ParamVtable) {
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr(label));
        this->initializeListNode(*ss_name, *ss_label, meta, obj);
        this->mValue = val;
    }
};

template <typename T, u32 ObjVtable, u32 ParamVtable> struct MusicMinMax : public MusicParamObj {
    MusicMinMax(T min_val, T max_val, const sead::SafeString& name, const sead::SafeString& label,
                const sead::SafeString& meta, agl::utl::IParameterList* parent)
        : mLabel(label), mMeta(meta), mMin(min_val, "Min", "", mMeta, this),
          mMax(max_val, "Max", "", mMeta, this) {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(ObjVtable);
#else
        (void)ObjVtable;
#endif
        parent->addObj(this, name);
    }

    MusicMinMax(T min_val, T max_val, const char* name, u32 label_addr, const char* label,
                u32 meta_addr, const char* meta, agl::utl::IParameterList* parent)
        : mLabel(label_addr, label), mMeta(meta_addr, meta), mMin(min_val, "Min", "", mMeta, this),
          mMax(max_val, "Max", "", mMeta, this) {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(ObjVtable);
#else
        (void)ObjVtable;
#endif
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        parent->addObj(this, *ss_name);
    }

    MusicFixedStr<64, 0x102db8e0u, 0x102db910u> mLabel;
    MusicFixedStr<32, 0x102db878u, 0x102db8a8u> mMeta;
    MusicMinMaxParam<T, ParamVtable> mMin;
    MusicMinMaxParam<T, ParamVtable> mMax;
};
using MusicMinMaxU32 = MusicMinMax<u32, 0x102dbc9cu, kMusicParamU32Vtable>;
using MusicMinMaxS32 = MusicMinMax<s32, 0x102dbce4u, kMusicParamS32Vtable>;
using MusicMinMaxF32 = MusicMinMax<f32, 0x102dbd2cu, kMusicParamF32Vtable>;
BOTW_CHECK_SIZE(MusicMinMaxF32, 0xb4);

struct EnvBgmParamPerType : public MusicParamObj {
    EnvBgmParamPerType();

    agl::utl::Parameter<u32> mBpm;
    agl::utl::Parameter<u32> mPart0FirstWaitCount;
    agl::utl::Parameter<u32> mPart1FirstWaitCount;
    agl::utl::Parameter<u32> mPart2FirstWaitCount;
    agl::utl::Parameter<u32> mPart3FirstWaitCount;
};
BOTW_CHECK_SIZE(EnvBgmParamPerType, 0x6c);

class EnvBgmInfo : public MusicInfo {
  public:
    EnvBgmInfo();

    agl::utl::ParameterList mHeader;
    MusicParamObj mData;
    sead::Buffer<EnvBgmParamPerType> mParamPerTypes;
    agl::utl::Parameter<f32> mEnableWaitSec;
    agl::utl::Parameter<s32> mDistanceOfCheckingActiveEnemy;
    agl::utl::Parameter<f32> mTimeDay;
    agl::utl::Parameter<f32> mTimeNight;
    MusicMinMaxF32 mConstVolume;
    MusicMinMaxF32 mConstPan;
    agl::utl::Parameter<u32> mMasterBeatBase;
    MusicMinMaxS32 mMasterBeatRate;
    MusicMinMaxF32 mPart0Volume;
    MusicMinMaxF32 mPart0Pan;
    agl::utl::Parameter<u32> mPart1SegmentAWaitCountBase;
    MusicMinMaxU32 mPart1SegmentAWaitCountRate;
    agl::utl::Parameter<u32> mPart1SegmentBWaitCountBase;
    MusicMinMaxU32 mPart1SegmentBWaitCountRate;
    agl::utl::Parameter<u32> mPart1SegmentCWaitCountBase;
    MusicMinMaxU32 mPart1SegmentCWaitCountRate;
    MusicMinMaxF32 mPart1Volume;
    MusicMinMaxF32 mPart1Pan;
    agl::utl::Parameter<u32> mPart2WaitCountBase;
    MusicMinMaxU32 mPart2WaitCountRate;
    MusicMinMaxF32 mPart2Volume;
    agl::utl::Parameter<u32> mPart3WaitCountBase;
    MusicMinMaxU32 mPart3WaitCountRate;
    MusicMinMaxF32 mPart3Volume;
    MusicMinMaxF32 mPart3Pan;
};
BOTW_CHECK_SIZE(EnvBgmInfo, 0xd08);

class HorseBgmInfo : public MusicInfo {
  public:
    HorseBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mTimeDay;
    agl::utl::Parameter<f32> mTimeNight;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeInSec;
    agl::utl::Parameter<f32> mMinVolume;
    agl::utl::Parameter<f32> mFadeOutWaitSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mPlayingSecUseOutro;
    agl::utl::Parameter<f32> mIgnoreRequestSec;
};
BOTW_CHECK_SIZE(HorseBgmInfo, 0x240);

class TemperatureBgmInfo : public MusicInfo {
  public:
    struct ParamPerType : public MusicParamObj {
        ParamPerType();

        agl::utl::Parameter<f32> mTemperatureThreshold;
        agl::utl::Parameter<f32> mFadeOutSec;
        agl::utl::Parameter<f32> mCancelFadeSec;
    };

    TemperatureBgmInfo() {
        mParamPerTypes.mSize = 0;
        mParamPerTypes.mBuffer = nullptr;
    }

    agl::utl::IParameterList mData;
    sead::Buffer<ParamPerType> mParamPerTypes;
};
BOTW_CHECK_SIZE(TemperatureBgmInfo::ParamPerType, 0x4c);
BOTW_CHECK_SIZE(TemperatureBgmInfo, 0x1c0);

class SpotBgmInfo : public MusicInfo {
  public:
    SpotBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mTimeDay;
    agl::utl::Parameter<f32> mTimeNight;
    agl::utl::Parameter<f32> mFilterOnFadeSec;
    agl::utl::Parameter<f32> mFilterOffFadeSec;
    agl::utl::Parameter<f32> mFilterValueLo;
    agl::utl::Parameter<f32> mFilterValueHi;
    agl::utl::Parameter<f32> mSubTrackNearDistance;
    agl::utl::Parameter<f32> mSubTrackFarDistance;
    agl::utl::Parameter<f32> mSubTrackVolumeMaxDelta;
    agl::utl::Parameter<f32> mAllowFadeInSec;
    agl::utl::Parameter<f32> mAllowFadeOutSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mCullingYFadeOutSec;
    agl::utl::Parameter<f32> mCullingYFadeInSec;
};
BOTW_CHECK_SIZE(SpotBgmInfo, 0x290);

class MazeForestBgmInfo : public MusicInfo {
  public:
    MazeForestBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeInSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mVolumeNormal;
    agl::utl::Parameter<f32> mLostBoostSec;
    agl::utl::Parameter<f32> mLostBoostCancelSec;
};
BOTW_CHECK_SIZE(MazeForestBgmInfo, 0x210);

class CastleBgmInfo : public MusicInfo {
  public:
    CastleBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mFadeOutWaitSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mToIndoorWaitSec;
    agl::utl::Parameter<f32> mToIndoorFadeSec;
    agl::utl::Parameter<f32> mToOutdoorFadeSec;
    agl::utl::Parameter<f32> mBattleWaitSec;
    agl::utl::Parameter<f32> mBattleFadeInSec;
    agl::utl::Parameter<f32> mBattleFadeOutSec;
};
BOTW_CHECK_SIZE(CastleBgmInfo, 0x230);

class BigMazeBgmInfo : public MusicInfo {
  public:
    BigMazeBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeInSec;
    agl::utl::Parameter<f32> mFadeOutSec;
};
BOTW_CHECK_SIZE(BigMazeBgmInfo, 0x1e0);

class AnimalMasterBgmInfo : public MusicInfo {
  public:
    AnimalMasterBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeInSec;
    agl::utl::Parameter<f32> mFadeOutSec;
};
BOTW_CHECK_SIZE(AnimalMasterBgmInfo, 0x1e0);

class FieldBattleBgmInfo : public MusicInfo {
  public:
    FieldBattleBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<u32> mBpm;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeInSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mFeelPlayingSec;
    agl::utl::Parameter<f32> mEasy1_OddsByKey0;
    agl::utl::Parameter<f32> mEasy1_OddsByKey1;
    agl::utl::Parameter<f32> mEasy1R_OddsBySameKey;
    agl::utl::Parameter<f32> mEasy5_OddsBySameKey;
    agl::utl::Parameter<f32> mMiddle0_OddsBySameKey;
    agl::utl::Parameter<f32> mHard0_OddsBySameKey;
    agl::utl::Parameter<f32> mHard1_OddsBySameKey;
    agl::utl::Parameter<f32> mHard1F_OddsBySameKey;
    agl::utl::Parameter<f32> mOddsByKeySubId0;
    agl::utl::Parameter<s32> mTension_SkipEasy2;
    agl::utl::Parameter<s32> mTension_SkipEasy5;
    agl::utl::Parameter<s32> mTension_SkipMiddle1;
    agl::utl::Parameter<s32> mTension_SkipHard;
    agl::utl::Parameter<u32> mReserveHitWaitBeat;
    agl::utl::Parameter<u32> mHitChainGridThreshold;
    agl::utl::Parameter<u32> mIgnoreReserveHitGrid_Chain0;
    agl::utl::Parameter<u32> mIgnoreReserveHitGrid_Chain1;
    agl::utl::Parameter<u32> mIgnoreReserveHitGrid_Chain2;
    agl::utl::Parameter<s32> mStopMainBgmWaitBeat;
    agl::utl::Parameter<u32> mReserveOutroWaitBeat;
};
BOTW_CHECK_SIZE(FieldBattleBgmInfo, 0x340);

class BossBgmInfo : public MusicInfo {
  public:
    BossBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mOutroWaitSec;
    agl::utl::Parameter<f32> mChangeTypeFadeOutSec;
    agl::utl::Parameter<f32> mFeelPlayingSec;
};
BOTW_CHECK_SIZE(BossBgmInfo, 0x200);

class SandwormBgmInfo : public BossBgmInfo {
  public:
    SandwormBgmInfo();

    agl::utl::Parameter<f32> mAngryStartFadeSec;
    agl::utl::Parameter<f32> mAngryEndFadeSec;
    agl::utl::Parameter<f32> mChanceStartWaitSec;
};
BOTW_CHECK_SIZE(SandwormBgmInfo, 0x230);

class AssassinSeniorBgmInfo : public MusicInfo {
  public:
    AssassinSeniorBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mToDemoFadeSec;
    agl::utl::Parameter<f32> mToBattleFadeSec;
    agl::utl::Parameter<f32> mFeelPlayingSec;
};
BOTW_CHECK_SIZE(AssassinSeniorBgmInfo, 0x1f0);

class GuardianBgmInfo : public MusicInfo {
  public:
    GuardianBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeOutWaitSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mFeelPlayingSec;
    agl::utl::Parameter<s32> mDamageThresholdHitReserve;
    agl::utl::Parameter<f32> mCancelHitSec;
    agl::utl::Parameter<f32> mIgnoreReserveCountDownSec;
    agl::utl::Parameter<u32> mMarkerIdHitSectionB;
    agl::utl::Parameter<u32> mMarkerIdHitSectionC;
    agl::utl::Parameter<u32> mMarkerIdHitSectionA;
    agl::utl::Parameter<s32> mMarkerCallbackOffsetSample;
};
BOTW_CHECK_SIZE(GuardianBgmInfo, 0x260);

class GuardianFixedBgmInfo : public MusicInfo {
  public:
    GuardianFixedBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mFadeWaitSec;
    agl::utl::Parameter<f32> mFeelPlayingSec;
};
BOTW_CHECK_SIZE(GuardianFixedBgmInfo, 0x1f0);

class DragonBgmInfo : public MusicInfo {
  public:
    struct ParamPerType : public MusicParamObj {
        ParamPerType();

        agl::utl::Parameter<f32> mDistanceThreshold;
        agl::utl::Parameter<f32> mPlayWaitSec;
        agl::utl::Parameter<f32> mFadeInSec;
        agl::utl::Parameter<f32> mFadeWaitSec;
        agl::utl::Parameter<f32> mFadeOutSec;
    };

    DragonBgmInfo() {
        mParamPerTypes.mSize = 0;
        mParamPerTypes.mBuffer = nullptr;
    }

    agl::utl::IParameterList mData;
    sead::Buffer<ParamPerType> mParamPerTypes;
};
BOTW_CHECK_SIZE(DragonBgmInfo::ParamPerType, 0x6c);
BOTW_CHECK_SIZE(DragonBgmInfo, 0x1c0);

class EventBgmRemainsElecBattleInfo : public MusicInfo {
  public:
    EventBgmRemainsElecBattleInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mMinVolumeOutStorm;
    agl::utl::Parameter<f32> mFadeInSecOutStorm;
    agl::utl::Parameter<f32> mFadeOutSecOutStorm;
    agl::utl::Parameter<f32> mMinVolumeWakeBoarding;
    agl::utl::Parameter<f32> mFadeInSecWakeBoarding;
    agl::utl::Parameter<f32> mFadeOutSecWakeBoarding;
};
BOTW_CHECK_SIZE(EventBgmRemainsElecBattleInfo, 0x210);

class EventBgmRemainsFireBattleInfo : public MusicInfo {
  public:
    EventBgmRemainsFireBattleInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mFoundFadeOutSec;
    agl::utl::Parameter<f32> mFoundWaitSec;
    agl::utl::Parameter<f32> mFoundAgainWaitSec;
};
BOTW_CHECK_SIZE(EventBgmRemainsFireBattleInfo, 0x1e0);

class DungeonNormalBgmInfo : public MusicInfo {
  public:
    struct PartChangeOdds : public MusicParamObj {
        PartChangeOdds();

        agl::utl::Parameter<f32> mOdds_1To1;
        agl::utl::Parameter<f32> mOdds_2To1;
        agl::utl::Parameter<f32> mOdds_2To2;
        agl::utl::Parameter<f32> mOdds_3To2;
        agl::utl::Parameter<f32> mOdds_3To3;
        agl::utl::Parameter<f32> mOdds_4To3;
    };

    DungeonNormalBgmInfo();
    void init(sead::Heap* heap);

    agl::utl::IParameterList mHeader;
    sead::Buffer<PartChangeOdds> mPartChangeOdds;
    MusicParamObj mData;
    agl::utl::Parameter<u32> mLoopNumForOddsId2;
    agl::utl::Parameter<u32> mLoopNumForOddsId3;
    agl::utl::Parameter<u32> mMaxPartChainThreshold;
    agl::utl::Parameter<f32> mOdds_FirstArp;
    agl::utl::Parameter<f32> mTitleDelaySec;
};
BOTW_CHECK_SIZE(DungeonNormalBgmInfo::PartChangeOdds, 0x7c);
BOTW_CHECK_SIZE(DungeonNormalBgmInfo, 0x22c);

class DungeonRewardBgmInfo : public MusicInfo {
  public:
    DungeonRewardBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mOddsPlayableString;
    agl::utl::Parameter<f32> mTitleDelaySec;
};
BOTW_CHECK_SIZE(DungeonRewardBgmInfo, 0x1d0);

class DungeonBattleBgmInfo : public MusicInfo {
  public:
    DungeonBattleBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mPlayWaitSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mVolumeNormal;
};
BOTW_CHECK_SIZE(DungeonBattleBgmInfo, 0x1e0);

class RemainsNormalBgmInfo : public MusicInfo {
  public:
    RemainsNormalBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mFadeOutSecA;
    agl::utl::Parameter<f32> mFadeOutSecB;
    agl::utl::Parameter<f32> mFadeOutSecZ;
    agl::utl::Parameter<f32> mCrossFadeSec;
};
BOTW_CHECK_SIZE(RemainsNormalBgmInfo, 0x1f0);

class GanonGrudgeBattleBgmInfo : public MusicInfo {
  public:
    GanonGrudgeBattleBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mFadeInSec;
    agl::utl::Parameter<f32> mFadeOutSec;
    agl::utl::Parameter<f32> mFeelPlayingSec;
};
BOTW_CHECK_SIZE(GanonGrudgeBattleBgmInfo, 0x1e0);

class TutorialDungeonBattleBgmInfo : public MusicInfo {
  public:
    TutorialDungeonBattleBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mTransitionDelaySec;
    agl::utl::Parameter<f32> mOutroDelaySec;
};
BOTW_CHECK_SIZE(TutorialDungeonBattleBgmInfo, 0x1d0);

class GanonBeastBgmInfo : public MusicInfo {
  public:
    GanonBeastBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mStartDelaySec;
    agl::utl::Parameter<f32> mRetryDelaySec;
    agl::utl::Parameter<f32> m1To2TransitionDelaySec;
    agl::utl::Parameter<f32> m2To3TransitionDelaySec;
    agl::utl::Parameter<f32> mFadeOutSec;
};
BOTW_CHECK_SIZE(GanonBeastBgmInfo, 0x200);

class FinalTrialBossBattleBgmInfo : public MusicInfo {
  public:
    FinalTrialBossBattleBgmInfo();
    void init(sead::Heap* heap);

    MusicParamObj mData;
    agl::utl::Parameter<f32> mTransformDemoWaitSec;
    agl::utl::Parameter<f32> mFadeSecToTransformDemo;
    agl::utl::Parameter<u32> mCurveTypeToTransformDemo;
    agl::utl::Parameter<f32> mFadeSecFromTransformDemo;
    agl::utl::Parameter<u32> mCurveTypeFromTransformDemo;
    agl::utl::Parameter<f32> mFadeSecLevel3To4;
    agl::utl::Parameter<u32> mCurveTypeLevel3To4;
    agl::utl::Parameter<f32> mStopFadeSec;
};
BOTW_CHECK_SIZE(FinalTrialBossBattleBgmInfo, 0x230);

class EnvPaletteReactiveBgmInfo : public MusicInfo {
  public:
    struct ParamPerType : public MusicParamObj {
        ParamPerType();

        agl::utl::Parameter<f32> mPlayWaitSec;
        agl::utl::Parameter<f32> mFadeInSec;
        agl::utl::Parameter<f32> mFadeOutSec;
    };

    EnvPaletteReactiveBgmInfo() {
        mParamPerTypes.mSize = 0;
        mParamPerTypes.mBuffer = nullptr;
    }

    agl::utl::IParameterList mData;
    sead::Buffer<ParamPerType> mParamPerTypes;
};
BOTW_CHECK_SIZE(EnvPaletteReactiveBgmInfo::ParamPerType, 0x4c);
BOTW_CHECK_SIZE(EnvPaletteReactiveBgmInfo, 0x1c0);

} // namespace ksys::snd
