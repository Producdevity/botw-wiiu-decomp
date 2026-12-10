// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSpinFlyAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SpinFlyAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a8f4u, 0x1048a8f0u, 0x100a7c80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048998cu, 0x10489990u, 0x100a7c70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489984u, 0x10489988u, 0x100a7c60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a7c50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7c40u>>(type);
}

bool SpinFlyAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e5da0u, this, heap);
}
void SpinFlyAttack::leave_() { botw::abi::tail_call<void>(0x022e5df8u, this); }

void SpinFlyAttack::loadParams_() {
    botw::abi::call<void>(0x022e5dfcu, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

void SpinFlyAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022e5da4u, this);
    detail::writeField<f32>(this, 0xa0, 0.0f);
    detail::writeField<f32>(this, 0xa4, 0.0f);
}

void SpinFlyAttack::calc_() {
    botw::abi::call<void>(0x037941f0u, detail::fieldPtr(this, 0xa0), detail::ptrOf(mRotSpeed_s),
                          0.5f);
    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0xa0));
    botw::abi::call<void>(0x022e5df4u, this);
}

BOTW_EXPORT(0x023ed71c, &SpinFlyAttack::enter_);
BOTW_EXPORT(0x023ed758, &SpinFlyAttack::calc_);
BOTW_EXPORT(0x023ed7a8, &SpinFlyAttack::loadParams_);
BOTW_EXPORT(0x023ed718, &SpinFlyAttack::init_);
BOTW_EXPORT(0x023ed7a4, &SpinFlyAttack::leave_);
BOTW_EXPORT(0x023ed6c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e6184u>);
BOTW_EXPORT(0x023edaa8, &SpinFlyAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
