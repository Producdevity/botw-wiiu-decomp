// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalLegTurnAutoSpeed.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AnimalLegTurnAutoSpeed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874a4u, 0x104874a0u, 0x10017858u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10017848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017828u>>(type);
}

bool AnimalLegTurnAutoSpeed::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e7c74u, this, heap);
}
void AnimalLegTurnAutoSpeed::leave_() { botw::abi::tail_call<void>(0x021e8108u, this); }

void AnimalLegTurnAutoSpeed::loadParams_() {
    botw::abi::call<void>(0x021e810cu, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AnimalLegTurnAutoSpeed::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x148, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x40, 0.0f);
    detail::writeField<f32>(this, 0x3c, 0.600000024f);
    detail::writeField<f32>(this, 0x158, 0.0f);
    detail::writeField<f32>(this, 0x38, 0.600000024f);
    botw::abi::call<void>(0x020c498cu, this);
    botw::abi::call<void>(0x021e7c7cu, this, params);
}

BOTW_EXPORT(0x020c4c98, &AnimalLegTurnAutoSpeed::enter_);
BOTW_EXPORT(0x020c5504, &AnimalLegTurnAutoSpeed::loadParams_);
BOTW_EXPORT(0x020c4988, &AnimalLegTurnAutoSpeed::init_);
BOTW_EXPORT(0x020c5500, &AnimalLegTurnAutoSpeed::leave_);
BOTW_EXPORT(0x020c5938, &AnimalLegTurnAutoSpeed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
