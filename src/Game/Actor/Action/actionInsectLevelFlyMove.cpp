// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInsectLevelFlyMove.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

bool InsectLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896a8u, 0x104896acu, 0x1007242cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104896a0u, 0x104896a4u, 0x1007241cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x1007240cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100723fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100723ecu>>(type);
}

bool InsectLevelFlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e1330u, this, heap);
}
void InsectLevelFlyMove::leave_() { botw::abi::tail_call<void>(0x022e1398u, this); }

void InsectLevelFlyMove::loadParams_() {
    botw::abi::call<void>(0x022e139cu, this);
    getStaticParam(&mReduceSpeedRateWithWind_s, "ReduceSpeedRateWithWind");
    getStaticParam(&mWindVelocityLimit4Reduce_s, "WindVelocityLimit4Reduce");
}

void InsectLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022e1334u, this);
    detail::writeField<f32>(this, 0xe4, 1.0f);
    detail::writeField<f32>(this, 0xe8, 1.0f);
}

void InsectLevelFlyMove::calc_() {
    botw::abi::call<void>(0x022e1394u, this);
    const f32 threshold = detail::readGlobal<f32>(0x1007243cu);
    const f32 reduce_rate = static_cast<f32>(*detail::ptrOf(mReduceSpeedRateWithWind_s));
    if (reduce_rate >= threshold)
        return;

    void* actor = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys == nullptr)
        return;

    void* area = detail::vcallAt<void*>(actor, 0xe8, 0x30c);
    if (area == nullptr)
        return;

    const f32 min_wind = detail::readGlobal<f32>(0x10072440u);
    f32 wind_limit = static_cast<f32>(*detail::ptrOf(mWindVelocityLimit4Reduce_s));
    if (wind_limit <= min_wind)
        wind_limit = detail::readGlobal<f32>(0x10072444u);

    const void* wind_vec = ((detail::readField<u32>(area, 8) >> 24) & 1u) == 0u
                               ? detail::fieldPtr(area, 0xac)
                               : detail::globalPtr(0x10549dd0u);
    f32 wind_speed = botw::abi::call<f32>(0x03c6fcf0u, wind_vec);

    botw::GuestLocal<be<f32>> target_scale;
    const f32 blend_rate = detail::readGlobal<f32>(0x10072448u);
    if (wind_speed >= min_wind) {
        *target_scale = std::fmaf(reduce_rate - threshold, min_wind / wind_limit, threshold);
    } else {
        if (wind_speed > wind_limit)
            wind_speed = wind_limit;
        *target_scale = std::fmaf(reduce_rate - threshold, wind_speed / wind_limit, threshold);
    }
    botw::abi::call<void>(0x037941f0u, detail::fieldPtr(this, 0xe4), target_scale.ptr(),
                          blend_rate);

    botw::GuestLocal<sead::Vector3f> vel;
    botw::abi::call<void>(0x0344a890u, phys, vel.ptr());
    const f32 scale = detail::readField<f32>(this, 0xe4);
    vel->x = static_cast<f32>(vel->x) * scale;
    vel->y = static_cast<f32>(vel->y) * scale;
    vel->z = static_cast<f32>(vel->z) * scale;
    botw::abi::call<void>(0x0344ae90u, phys, vel.ptr());
}

BOTW_EXPORT(0x022ab63c, &InsectLevelFlyMove::enter_);
BOTW_EXPORT(0x022ab678, &InsectLevelFlyMove::calc_);
BOTW_EXPORT(0x022ab810, &InsectLevelFlyMove::loadParams_);
BOTW_EXPORT(0x022ab638, &InsectLevelFlyMove::init_);
BOTW_EXPORT(0x022ab80c, &InsectLevelFlyMove::leave_);
BOTW_EXPORT(0x022ab5e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);
BOTW_EXPORT(0x022ab974, &InsectLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
