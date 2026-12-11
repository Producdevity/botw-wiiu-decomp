// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHover.h"
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Hover::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022a01c4u, this, params);
    const f32 timeRand =
        static_cast<f32>(static_cast<f64>(static_cast<s32>(*detail::ptrOf(mTimeRand_s))));
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 bits = botw::abi::call<u32>(0x030c499cu, rng);
    const f32 time = static_cast<f32>(static_cast<f64>(static_cast<s32>(*detail::ptrOf(mTime_s))));
    const f32 randomUnit = std::bit_cast<f32>((bits >> 9) | 0x3f800000u) - 1.0f;
    const f32 hoverTime = std::fmaf(randomUnit, timeRand, time);
    mHoverTime = hoverTime;
    mHoverTimeCopy = hoverTime;
    mHoverDir = -1.0f;
    auto* asName = detail::ptrOf(*reinterpret_cast<const gptr<const char>*>(&mASName_s));
    if (static_cast<u8>(*asName) != *reinterpret_cast<const u8*>(detail::globalPtr(0x10263a00u))) {
        detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this,
                              detail::ptrOf(*reinterpret_cast<const gptr<const char>*>(&mASName_s)),
                              1u, 0u, 0u, -1.0f);
    }
}

bool Hover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487930u, 0x1048792cu, 0x10070020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x10070010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x10070000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006ffe0u>>(type);
}

bool Hover::init_(sead::Heap* heap) { return botw::abi::tail_call<bool>(0x02231744u, this, heap); }
void Hover::leave_() { botw::abi::tail_call<void>(0x022a02a8u, this); }

void Hover::loadParams_() {
    botw::abi::call<void>(0x022a02acu, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mASName_s, "ASName");
}

void Hover::calc_() {
    botw::abi::call<void>(0x022a01fcu, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mTime_s), 0x0);
    if (static_cast<s32>(val_1) <= 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(this, 0x38);
    if (fval_2 <= 1.1920929e-07f) {
        detail::setFinished(this);
        return;
    }
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x38));
}

BOTW_EXPORT(0x0229fce0, &Hover::enter_);
BOTW_EXPORT(0x0229fe08, &Hover::calc_);
BOTW_EXPORT(0x0229fe80, &Hover::loadParams_);
BOTW_EXPORT(0x0229fcdc, &Hover::init_);
BOTW_EXPORT(0x0229fe7c, &Hover::leave_);
BOTW_EXPORT(0x0229ffbc, &Hover::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022a00fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);

} // namespace uking::action
