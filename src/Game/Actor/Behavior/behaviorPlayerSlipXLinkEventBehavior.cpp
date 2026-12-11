// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerSlipXLinkEventBehavior.h"

#include <cmath>

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct PlayerActorView {
    BOTW_PAD(0x000, 0x0e8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(PlayerActorView, mVtable, 0x0e8);

struct PlayerSubView {
    gptr<const be<u32>> mVtable;
};

struct SlipDataView {
    u8 mIsSlipping;
    BOTW_PAD(0x01, 0x03);
    be<f32> mVec1[3];
    be<f32> mVec2[3];
};
BOTW_CHECK_OFFSET(SlipDataView, mIsSlipping, 0x00);
BOTW_CHECK_OFFSET(SlipDataView, mVec1, 0x04);
BOTW_CHECK_OFFSET(SlipDataView, mVec2, 0x10);

struct SlipInfoView {
    BOTW_PAD(0x000, 0x10c);
    SlipDataView mSlip;
};
BOTW_CHECK_OFFSET(SlipInfoView, mSlip, 0x10c);

struct SlipConfigView {
    be<u32> mStartFrame;
    be<u32> mEndFrame;
    be<f32> mSpeed2Min;
    be<f32> mWaveAmp;
    be<f32> mSpeed1Min;
    u8 mEnableWave;
    u8 mDefaultPeriod;
    u8 mScaleWaveBySpeed;
    u8 mRandomizePeriod;
    u8 mMinPeriod;
    u8 mMaxPeriod;
};
BOTW_CHECK_OFFSET(SlipConfigView, mStartFrame, 0x00);
BOTW_CHECK_OFFSET(SlipConfigView, mEndFrame, 0x04);
BOTW_CHECK_OFFSET(SlipConfigView, mSpeed2Min, 0x08);
BOTW_CHECK_OFFSET(SlipConfigView, mWaveAmp, 0x0c);
BOTW_CHECK_OFFSET(SlipConfigView, mSpeed1Min, 0x10);
BOTW_CHECK_OFFSET(SlipConfigView, mEnableWave, 0x14);
BOTW_CHECK_OFFSET(SlipConfigView, mDefaultPeriod, 0x15);
BOTW_CHECK_OFFSET(SlipConfigView, mScaleWaveBySpeed, 0x16);
BOTW_CHECK_OFFSET(SlipConfigView, mRandomizePeriod, 0x17);
BOTW_CHECK_OFFSET(SlipConfigView, mMinPeriod, 0x18);
BOTW_CHECK_OFFSET(SlipConfigView, mMaxPeriod, 0x19);

struct XLinkHandleObjView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mId;
    BOTW_PAD(0x10, 0x44);
    be<u16> mFlagsA;
    be<u16> mFlagsB;
    be<f32> mValue;
};
BOTW_CHECK_OFFSET(XLinkHandleObjView, mId, 0x0c);
BOTW_CHECK_OFFSET(XLinkHandleObjView, mFlagsA, 0x54);
BOTW_CHECK_OFFSET(XLinkHandleObjView, mFlagsB, 0x56);
BOTW_CHECK_OFFSET(XLinkHandleObjView, mValue, 0x58);

constexpr u32 kSlipConfigAddr = 0x1046d8b8u;
constexpr u32 kRandomMgrAddr = 0x1046c948u;
#endif
} // namespace

void PlayerSlipXLinkEventBehavior::enter() {
    mTimer0 = 0u;
    mTimer1 = 0u;
    mIsActive = 0;
}

BOTW_EXPORT(0x0334a4a0, &PlayerSlipXLinkEventBehavior::enter);

void PlayerSlipXLinkEventBehavior::calc() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<PlayerActorView*>(mActor.get());
    auto* sub = botw::abi::call<PlayerSubView*>(static_cast<u32>(actor->mVtable[259]), actor);
    auto* info = botw::abi::call<SlipInfoView*>(static_cast<u32>(sub->mVtable[29]), sub);
    auto& slip = info->mSlip;

    const f32 speed1 = botw::abi::call<f32>(0x03c6fcf0u, &slip.mVec1[0]);
    const f32 speed2 = botw::abi::call<f32>(0x03c6fcf0u, &slip.mVec2[0]);
    botw::abi::call<void>(0x0383eb84u, mActor.get(), 27u, 0u, speed1);
    botw::abi::call<void>(0x0383eb84u, mActor.get(), 28u, 0u, speed2);

    const auto* cfg = botw::guest_to_host<const SlipConfigView>(kSlipConfigAddr);
    if (slip.mIsSlipping != 0u) {
        const u32 frames = static_cast<u32>(mTimer0) + 1u;
        mTimer0 = frames;
        if (frames >= static_cast<u32>(cfg->mStartFrame)) {
            if (mIsActive == 0u)
                mFlag2c = cfg->mDefaultPeriod;
            mTimer1 = 0u;
            mIsActive = 1u;
        }
    } else {
        const u32 stop_frames = static_cast<u32>(mTimer1) + 1u;
        mTimer1 = stop_frames;
        if (stop_frames >= static_cast<u32>(cfg->mEndFrame)) {
            mTimer0 = 0u;
            mIsActive = 0u;
        }
    }

    if (mIsActive == 0u)
        return;
    if (speed2 < static_cast<f32>(cfg->mSpeed2Min))
        return;

    const char* ev_name = botw::guest_to_host<const char>(0x102b48f8u);
    botw::abi::call<void>(0x0383ea00u, mActor.get(), ev_name, 1u, &mEventHandle[0]);

    if (cfg->mEnableWave == 0u)
        return;
    if (speed1 < static_cast<f32>(cfg->mSpeed1Min))
        return;

    const f32 c_two_pi = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102b48e8u));
    const f32 phase = (static_cast<f32>(static_cast<u32>(mTimer0)) /
                       static_cast<f32>(static_cast<u32>(mFlag2c))) *
                      c_two_pi;
    const f32 wave = botw::abi::call<f32>(0x04210d48u, phase);

    f32 amp = static_cast<f32>(cfg->mWaveAmp);
    const f32 c_one = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102b48ecu));
    if (cfg->mScaleWaveBySpeed != 0u) {
        const f32 s_min = static_cast<f32>(cfg->mSpeed1Min);
        const f32 s_max = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102b48f0u));
        f32 t = (speed1 - s_min) / (s_max - s_min);
        if (t > c_one)
            t = c_one;
        amp = amp * t;
    }

    const f32 val = std::fmaf(wave, amp, c_one);
    auto* handle_obj = static_cast<XLinkHandleObjView*>(mHandleObj.get());
    if (handle_obj && static_cast<u32>(handle_obj->mId) == static_cast<u32>(mHandleId)) {
        const f32 c_min_val = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102b48f4u));
        const f32 clamped = (val >= 0.0f) ? val : c_min_val;
        handle_obj->mFlagsA = static_cast<u16>(handle_obj->mFlagsA) | 1u;
        handle_obj->mFlagsB = static_cast<u16>(handle_obj->mFlagsB) | 1u;
        handle_obj->mValue = clamped;
    }

    if (cfg->mRandomizePeriod != 0u) {
        const u32 frames = static_cast<u32>(mTimer0);
        const u32 period = static_cast<u32>(mFlag2c);
        const u32 q = (period != 0u) ? (frames / period) : 0u;
        if (frames - q * period == 0u) {
            const u32 min_p = static_cast<u32>(cfg->mMinPeriod);
            const u32 max_p = static_cast<u32>(cfg->mMaxPeriod);
            const u32 span = (max_p + 1u) - min_p;
            auto* rng = botw::guest_to_host<gptr<void>>(kRandomMgrAddr)->get();
            const u32 rnd = botw::abi::call<u32>(0x030c499cu, rng);
            const u32 pick =
                static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(span)) >> 32) + min_p;
            mFlag2c = static_cast<u8>(pick);
        }
    }
#endif
}

BOTW_EXPORT(0x0334a4b4, &PlayerSlipXLinkEventBehavior::calc);

void PlayerSlipXLinkEventBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0383eb84u, mActor.raw(), 27u, 0u, 0.0f);
    botw::abi::call<void>(0x0383eb84u, mActor.raw(), 28u, 0u, 0.0f);
#endif
}

BOTW_EXPORT(0x0334a780, &PlayerSlipXLinkEventBehavior::leave);

} // namespace uking::behavior
