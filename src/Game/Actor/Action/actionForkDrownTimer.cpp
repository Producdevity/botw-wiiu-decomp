// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDrownTimer.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct DrownDamageRequest {
    u8 raw[0x34]{};
};

f32 u32ToFloat(u32 val, f64 bias) {
    const u64 bits = (0x43300000ULL << 32) | static_cast<u64>(val ^ 0x80000000u);
    f64 d{};
    std::memcpy(&d, &bits, sizeof(d));
    return static_cast<f32>(d - bias);
}

} // namespace

void ForkDrownTimer::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
}

bool ForkDrownTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a44u, 0x10488a48u, 0x10050de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050dd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050dc8u>>(type);
}

void ForkDrownTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkDrownTimer::calc_() {
    const f32 zero = detail::readGlobal<f32>(0x10050df8u);
    auto* actor = detail::ptrOf(mActor);
    const u8 water_state = detail::readField<u8>(actor, 0x437);

    bool in_deep_water = false;
    if (water_state != 0u) {
        const f32 water_y = detail::readField<f32>(actor, 0x474);
        const f32 actor_y = detail::readField<f32>(actor, 0x214);
        const f32 depth = water_y - actor_y;
        in_deep_water = !(depth < static_cast<f32>(*detail::ptrOf(mInWaterDepth_s)));
    }

    f32 remaining{};
    if (in_deep_water) {
        const f32 step = detail::readGlobal<f32>(0x10050e08u);
        botw::abi::call<void>(0x031251acu, &mTimerActor, step);
        remaining = static_cast<f32>(mTimerRemaining);
    } else {
        const f64 bias = detail::readGlobal<f64>(0x10050e00u);
        const u32 min_val = static_cast<u32>(mTimerMin);
        const u32 max_val = static_cast<u32>(mTimerMax);
        u32 chosen = min_val;
        if (min_val != max_val) {
            void* rng = detail::readGlobalPtr<void>(0x1046c948u);
            const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
            chosen = static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(max_val - min_val)) >>
                                      32) +
                     min_val;
        }
        remaining = u32ToFloat(chosen, bias);
        mTimerRemaining = remaining;
    }

    if (!(remaining > zero)) {
        if (void* life = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc)) {
            botw::GuestLocal<DrownDamageRequest> req;
            botw::abi::call<void>(0x02aeff1cu, req.ptr());
            detail::writeField<u32>(req.ptr(), 0x04, 0u);
            detail::writeField<u32>(req.ptr(), 0x14, 0x20u);
            detail::writeField<u32>(req.ptr(), 0x10, 0x16u);
            if (void* receiver = detail::readPtr(life, 0x04)) {
                detail::vcallAt<void>(receiver, 0x00, 0x2c, req.ptr());
            }
        }
    }
}

bool ForkDrownTimer::init_(sead::Heap* heap) {
    (void)heap;
    const s32 time = *mTime_s;
    mTimerMin = static_cast<u32>(time);
    mTimerMax = static_cast<u32>(time);
    mTimerRemaining = static_cast<f32>(time);
    return true;
}

BOTW_EXPORT(0x021fdbd8, &ForkDrownTimer::enter_);
BOTW_EXPORT(0x021fdbe8, &ForkDrownTimer::calc_);
BOTW_EXPORT(0x021fdaa8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021fdd98, &ForkDrownTimer::loadParams_);
BOTW_EXPORT(0x021fdf0c, &ForkDrownTimer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021fdafc, &ForkDrownTimer::init_);

} // namespace uking::action
