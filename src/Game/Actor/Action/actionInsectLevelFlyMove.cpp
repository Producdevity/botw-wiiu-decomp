// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInsectLevelFlyMove.h"

#include "Game/Actor/Action/actionCommon.h"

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

BOTW_EXPORT(0x022ab63c, &InsectLevelFlyMove::enter_);
BOTW_EXPORT(0x022ab810, &InsectLevelFlyMove::loadParams_);
BOTW_EXPORT(0x022ab638, &InsectLevelFlyMove::init_);
BOTW_EXPORT(0x022ab80c, &InsectLevelFlyMove::leave_);
BOTW_EXPORT(0x022ab5e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);
BOTW_EXPORT(0x022ab974, &InsectLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
