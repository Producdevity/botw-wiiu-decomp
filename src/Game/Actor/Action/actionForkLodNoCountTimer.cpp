// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLodNoCountTimer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkLodNoCountTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221d9f4u, this, params);
    const s32 minFrame = mWaitFrameMin;
    const s32 maxFrame = mWaitFrameMax;
    s32 frame = minFrame;
    if (static_cast<u32>(minFrame) != static_cast<u32>(maxFrame)) {
        auto* rng =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
        const u32 bits = botw::abi::call<u32>(0x030c499cu, rng);
        const u32 range = static_cast<u32>(maxFrame) - static_cast<u32>(minFrame);
        const u32 high = static_cast<u32>((static_cast<u64>(bits) * static_cast<u64>(range)) >> 32);
        frame = static_cast<s32>(high + static_cast<u32>(minFrame));
    }
    const f32 frames = static_cast<f32>(static_cast<f64>(frame));
    mWaitFrames = frames;
    if (static_cast<s32>(mState) == 2)
        mState = 0;
    if (frames < 0.0f)
        botw::abi::call<void>(0x0221da90u, this);
}

bool ForkLodNoCountTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488be8u, 0x10488becu, 0x10055470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10055460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055440u>>(type);
}

void ForkLodNoCountTimer::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkLodNoCountTimer::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mWaitFrameRand_s, "WaitFrameRand");
    getStaticParam(&mCamDist_s, "CamDist");
    getStaticParam(&mIsTrgStart_s, "IsTrgStart");
}

bool ForkLodNoCountTimer::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0221d9ecu, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsTrgStart_s), 0x0);
    detail::writeField<u32>(this, 0x28, static_cast<u32>((val_2 ^ 1u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mWaitFrameRand_s), 0x0);
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mWaitFrame_s), 0x0);
    if (static_cast<s32>(val_4) >= static_cast<s32>((val_4 + val_3))) {
        if (static_cast<s32>(val_4) <= static_cast<s32>((val_4 + val_3))) {
            detail::writeField<u32>(this, 0x38, static_cast<u32>((val_4 + val_3)));
            detail::writeField<u32>(this, 0x3c, static_cast<u32>((val_4 + val_3)));
            f32 fval_5 = detail::readField<f32>(detail::ptrOf(mCamDist_s), 0x0);
            detail::writeField<f32>(this, 0x34, fval_5);
            return true;
        }
        detail::writeField<u32>(this, 0x38, static_cast<u32>((val_4 + val_3)));
        detail::writeField<u32>(this, 0x3c, static_cast<u32>(val_4));
        f32 fval_6 = detail::readField<f32>(detail::ptrOf(mCamDist_s), 0x0);
        detail::writeField<f32>(this, 0x34, fval_6);
        return true;
    } else {
        if (static_cast<s32>(val_4) <= static_cast<s32>((val_4 + val_3))) {
            detail::writeField<u32>(this, 0x38, static_cast<u32>(val_4));
            detail::writeField<u32>(this, 0x3c, static_cast<u32>((val_4 + val_3)));
            f32 fval_7 = detail::readField<f32>(detail::ptrOf(mCamDist_s), 0x0);
            detail::writeField<f32>(this, 0x34, fval_7);
            return true;
        }
        detail::writeField<u32>(this, 0x38, static_cast<u32>(val_4));
        detail::writeField<u32>(this, 0x3c, static_cast<u32>(val_4));
        f32 fval_8 = detail::readField<f32>(detail::ptrOf(mCamDist_s), 0x0);
        detail::writeField<f32>(this, 0x34, fval_8);
        return true;
    }
}

void ForkLodNoCountTimer::calc_() {
    botw::abi::call<void>(0x0221da14u, this);
    f32 fval_1 = detail::readField<f32>(this, 0x30);
    if (!(fval_1 < 0.0f)) {
        botw::abi::call<void>(0x02b33194u, detail::fieldPtr(this, 0x28));
        return;
    }
    botw::abi::call<void>(0x0221da90u, this);
}

BOTW_EXPORT(0x02211050, &ForkLodNoCountTimer::enter_);
BOTW_EXPORT(0x02210fac, &ForkLodNoCountTimer::init_);
BOTW_EXPORT(0x02211144, &ForkLodNoCountTimer::calc_);
BOTW_EXPORT(0x02211348, &ForkLodNoCountTimer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02210f58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x022111a8, &ForkLodNoCountTimer::leave_);
BOTW_EXPORT(0x022111ac, &ForkLodNoCountTimer::loadParams_);

} // namespace uking::action
