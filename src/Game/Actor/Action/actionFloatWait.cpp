// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFloatWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void FloatWait::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        detail::setFailed(this);
        return;
    }

    const u32 check_res = botw::abi::call<u32>(0x021d4904u, this);
    const f32 k_ed8 = detail::readGlobal<f32>(0x10046ed8u);
    const f32 k_ee0 = detail::readGlobal<f32>(0x10046ee0u);

    if (check_res == 0u) {
        if (botw::abi::call<u32>(0x0344a464u, body) == 3u) {
            botw::GuestLocal<be<u32>> mode(1u);
            botw::abi::call<void>(0x0344a898u, body, mode.ptr());
        }

        botw::GuestLocal<sead::Vector3f> neg_up{};
        neg_up->x = -detail::readGlobal<f32>(0x10549de8u);
        neg_up->y = -detail::readGlobal<f32>(0x10549decu);
        neg_up->z = -detail::readGlobal<f32>(0x10549df0u);
        botw::abi::call<void>(0x02b73c60u, body, neg_up.ptr(), k_ee0);
        botw::abi::call<void>(0x02b744a0u, body, k_ee0);
        botw::abi::call<void>(0x03448b44u, body, k_ed8);

        const void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> front{};
        detail::writeField<u32>(front.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
        detail::writeField<u32>(front.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
        detail::writeField<u32>(front.ptr(), 0x8, detail::readField<u32>(actor, 0x220));
        botw::abi::call<void>(0x02b63230u, body, front.ptr());
        return;
    }

    botw::GuestLocal<be<u32>> mode(3u);
    botw::abi::call<void>(0x0344a898u, body, mode.ptr());
    botw::abi::call<void>(0x0344afc8u, body, detail::globalPtr(0x10549dd0u));

    if (detail::readField<u8>(body, 0x158) == 1u ||
        ((detail::readField<u16>(body, 0xe6) >> 4u) & 1u) != 0u) {
        const f32 factor_a = botw::abi::call<f32>(0x0344b76cu, body);
        const f32 k_ee4 = detail::readGlobal<f32>(0x10046ee4u);
        botw::GuestLocal<sead::Vector3f> impulse_a{};
        impulse_a->x = k_ed8 * factor_a;
        impulse_a->y = k_ee4 * factor_a;
        impulse_a->z = k_ed8 * factor_a;
        botw::abi::call<void>(0x0344b794u, body, impulse_a.ptr());
    } else {
        botw::abi::call<void>(0x0245cc44u, this);
    }

    const f32 dt = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    const f32 vx_dt = detail::readField<f32>(body, 0x14c) * dt;
    const f32 vy_dt = detail::readField<f32>(body, 0x150) * dt;
    const f32 vz_dt = detail::readField<f32>(body, 0x154) * dt;

    const f32 factor_b = botw::abi::call<f32>(0x0344b76cu, body);
    const f32 speed_rate = static_cast<f32>(*detail::ptrOf(mWaterEffectSpeedRate_s));
    botw::GuestLocal<sead::Vector3f> impulse_b{};
    impulse_b->x = (vx_dt * factor_b) * speed_rate;
    impulse_b->y = (vy_dt * factor_b) * speed_rate;
    impulse_b->z = (vz_dt * factor_b) * speed_rate;
    botw::abi::call<void>(0x0344b794u, body, impulse_b.ptr());

    botw::GuestLocal<sead::Vector3f> neg_up{};
    neg_up->x = -detail::readGlobal<f32>(0x10549de8u);
    neg_up->y = -detail::readGlobal<f32>(0x10549decu);
    neg_up->z = -detail::readGlobal<f32>(0x10549df0u);
    botw::abi::call<void>(0x02b73c60u, body, neg_up.ptr(), detail::readGlobal<f32>(0x10046ee8u));
    botw::abi::call<void>(0x02b744a0u, body, k_ee0);
}

bool FloatWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048865cu, 0x10488660u, 0x10046ec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x10046eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046e98u>>(type);
}

bool FloatWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245ca08u, this, heap);
}
void FloatWait::leave_() { botw::abi::tail_call<void>(0x0245cc48u, this); }

void FloatWait::loadParams_() {
    botw::abi::call<void>(0x0245cc9cu, this);
    getStaticParam(&mWaterEffectSpeedRate_s, "WaterEffectSpeedRate");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x021d4a68, &FloatWait::calc_);
BOTW_EXPORT(0x021d4dfc, &FloatWait::loadParams_);
BOTW_EXPORT(0x021d4900, &FloatWait::init_);
BOTW_EXPORT(0x021d4df8, &FloatWait::leave_);
BOTW_EXPORT(0x021d4f6c, &FloatWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
