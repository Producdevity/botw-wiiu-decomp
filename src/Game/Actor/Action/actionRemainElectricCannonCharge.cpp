// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainElectricCannonCharge.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RemainElectricCannonCharge::calc_() {
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x14),
                          detail::readGlobal<f32>(0x10092a48u));
    f32 charge_time = static_cast<f32>(*detail::ptrOf(mChargeTime_s));
    void* actor = detail::ptrOf(mActor);
    f32 elapsed = detail::readField<f32>(this, 0x14);
    void* effect = detail::readPtr(this, 0x18);
    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);
    const f32 ratio = elapsed / charge_time;

    if (effect && detail::readField<u32>(effect, 0x0c) == detail::readField<u32>(this, 0x1c)) {
        detail::writeField<f32>(effect, 0x64, pos_x);
        detail::writeField<f32>(effect, 0x68, pos_y);
        detail::writeField<f32>(effect, 0x6c, pos_z);
        detail::writeField<f32>(effect, 0x70, ratio);
        detail::writeField<f32>(effect, 0x74, ratio);
        detail::writeField<u32>(effect, 0x138, detail::readField<u32>(effect, 0x138) | 4u);
        detail::writeField<f32>(effect, 0x78, ratio);
        elapsed = detail::readField<f32>(this, 0x14);
        charge_time = static_cast<f32>(*detail::ptrOf(mChargeTime_s));
    }

    if (!(elapsed < charge_time)) {
        detail::setFinished(this);
    }

    if (detail::readField<u8>(this, 0x20) == 0u) {
        botw::abi::call<void>(0x02b273a4u, detail::fieldPtr(this, 0x24), detail::ptrOf(mActor));
        detail::writeField<u8>(this, 0x20, static_cast<u8>(1u));
    }
}

void RemainElectricCannonCharge::loadParams_() { getStaticParam(&mChargeTime_s, "ChargeTime"); }

bool RemainElectricCannonCharge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a228u, 0x1048a22cu, 0x100929f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100929e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100929d0u>>(type);
}

void RemainElectricCannonCharge::leave_() {
    constexpr u32 kFadeLog = 0x10092a00u;
    constexpr u32 kEndEvent = 0x02b27174u;
    mEffect.fade(kFadeLog);
    if (mEventId != 0u)
        botw::abi::call<void>(kEndEvent, mEvent);
}

BOTW_EXPORT(0x02375b98, &RemainElectricCannonCharge::calc_);
BOTW_EXPORT(0x02375d64, &RemainElectricCannonCharge::loadParams_);
BOTW_EXPORT(0x02375e84, &RemainElectricCannonCharge::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02375cb4, &RemainElectricCannonCharge::leave_);

} // namespace uking::action
