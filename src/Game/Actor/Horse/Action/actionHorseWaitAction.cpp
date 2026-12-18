// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseWaitActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel;
};
BOTW_CHECK_OFFSET(HorseWaitActorView, mModel, 0x394);

struct HorseUnitView {
    BOTW_PAD(0x00, 0x08);
    u8 mCtrl[0x05];
    u8 mPrevGear;
    BOTW_PAD(0x0e, 0x01);
    u8 mCurrentGear;
};
BOTW_CHECK_OFFSET(HorseUnitView, mCtrl, 0x08);
BOTW_CHECK_OFFSET(HorseUnitView, mPrevGear, 0x0d);
BOTW_CHECK_OFFSET(HorseUnitView, mCurrentGear, 0x0f);

} // namespace

bool HorseWaitAction::isFinished() {
    auto* actor = reinterpret_cast<HorseWaitActorView*>(detail::ptrOf(mActor));
    auto* cur =
        botw::abi::call<sead::SafeString*>(0x0370e458u, detail::ptrOf(actor->mModel), 0u, 0u);
    auto* wait_str = reinterpret_cast<sead::SafeString*>(detail::globalPtr(0x1054d5e8u));
    detail::vcallAt<void>(wait_str, 0x04, 0x1c);
    detail::vcallAt<void>(wait_str, 0x04, 0x1c);
    const char* lhs = wait_str->cstr();
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    const char* rhs = cur->cstr();

    bool is_wait = (lhs == rhs);
    if (!is_wait) {
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 a = static_cast<u8>(lhs[i]);
            const u8 b = static_cast<u8>(rhs[i]);
            if (a != b)
                break;
            if (a == nul) {
                is_wait = true;
                break;
            }
        }
    }

    if (mFlags.isOn(Flag_Finished))
        return true;
    if (!is_wait)
        return false;
    return botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0;
}

bool HorseWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x102a95f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a95e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a95d8u>>(type);
}

bool HorseWaitAction::init_(sead::Heap*) { return true; }

void HorseWaitAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.setDirect(mFlags.getDirect() | 0x4u);
    auto* horse_unit = detail::vcallAt<HorseUnitView*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!horse_unit) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    botw::abi::call<void>(0x032ffb74u, horse_unit->mCtrl);

    const f32 smooth_stop_frames = static_cast<f32>(*mSmoothStopFrames_s);
    if (smooth_stop_frames > 0.0f) {
        f32 out_frames = smooth_stop_frames;
        const u32 cur_gear = horse_unit->mCurrentGear;
        if (cur_gear == 3u || cur_gear == 4u) {
            const f32 frames_gear3 = static_cast<f32>(*mSmoothStopFramesGear3_s);
            const s32 use_gear = static_cast<s32>(*mUseGearType_s);
            if (frames_gear3 > 0.0f) {
                botw::GuestLocal<be<s32>> use_gear_arg{use_gear};
                botw::GuestLocal<be<s32>> target_gear{3};
                botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                      target_gear.ptr());
                out_frames = static_cast<f32>(*mSmoothStopFramesGear3_s);
            } else {
                botw::GuestLocal<be<s32>> use_gear_arg{use_gear};
                botw::GuestLocal<be<s32>> target_gear{2};
                botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                      target_gear.ptr());
            }
        } else if (cur_gear == 2u) {
            botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
            botw::GuestLocal<be<s32>> target_gear{1};
            botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(), target_gear.ptr());
        } else if (cur_gear == 1u) {
            if (static_cast<bool>(*mIsLight_s)) {
                botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                      detail::globalPtr(0x1054d708u), 0u);
            } else {
                botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
                botw::GuestLocal<be<s32>> target_gear{0};
                botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                      target_gear.ptr());
            }
        } else {
            bool did_courbette = false;
            if (static_cast<bool>(*mIsCourbetteEnabled_s)) {
                u32 gear = cur_gear;
                if (gear == 0u)
                    gear = horse_unit->mPrevGear;
                if (gear >= 3u) {
                    botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                          detail::globalPtr(0x1054d620u), 0u);
                    did_courbette = true;
                }
            }
            if (!did_courbette) {
                if (static_cast<bool>(*mIsLight_s)) {
                    botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl,
                                          detail::globalPtr(0x1054d708u), 0u);
                } else {
                    botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
                    botw::GuestLocal<be<s32>> target_gear{0};
                    botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(),
                                          target_gear.ptr());
                }
            }
        }
        mSmoothStopFrames = out_frames;
        mSmoothStopCounter = 0.0f;
        mIsSmoothStopDone = false;
    } else {
        if (static_cast<bool>(*mIsLight_s)) {
            botw::abi::call<void>(0x032fe034u, horse_unit->mCtrl, detail::globalPtr(0x1054d708u),
                                  0u);
        } else {
            botw::GuestLocal<be<s32>> use_gear_arg{static_cast<s32>(*mUseGearType_s)};
            botw::GuestLocal<be<s32>> target_gear{0};
            botw::abi::call<void>(0x032e1190u, horse_unit, use_gear_arg.ptr(), target_gear.ptr());
        }
        mSmoothStopCounter = 0.0f;
        mIsSmoothStopDone = false;
    }
}

void HorseWaitAction::leave_() {
    void* horse_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (horse_unit != nullptr)
        botw::abi::call<void>(0x034679dcu, horse_unit);
}

void HorseWaitAction::loadParams_() {
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mSmoothStopFrames_s, "SmoothStopFrames");
    getStaticParam(&mSmoothStopFramesGear3_s, "SmoothStopFramesGear3");
    getStaticParam(&mMinFramesGear1_s, "MinFramesGear1");
    getStaticParam(&mIsCourbetteEnabled_s, "IsCourbetteEnabled");
    getStaticParam(&mIsLight_s, "IsLight");
}

BOTW_EXPORT(0x032d47f4, &HorseWaitAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d3604, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d3658, &HorseWaitAction::init_);
BOTW_EXPORT(0x032d3660, &HorseWaitAction::enter_);
BOTW_EXPORT(0x032d44a4, &HorseWaitAction::leave_);
BOTW_EXPORT(0x032d44e0, &HorseWaitAction::loadParams_);
BOTW_EXPORT(0x032d45d4, &HorseWaitAction::isFinished);

} // namespace uking::action
