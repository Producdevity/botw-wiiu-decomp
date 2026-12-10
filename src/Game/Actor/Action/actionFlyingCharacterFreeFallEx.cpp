// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallEx.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FlyingCharacterFreeFallEx::loadParams_() {
    botw::abi::call<void>(0x021d7ec8u, this); // base::loadParams_
    getStaticParam(&mGravityScaleRate_s, "GravityScaleRate");
}

bool FlyingCharacterFreeFallEx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886ccu, 0x104886d0u, 0x100484b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104886bcu, 0x104886c0u, 0x100484a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10048490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10048480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10048470u>>(type);
}

bool FlyingCharacterFreeFallEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d7df0u, this, heap);
}
void FlyingCharacterFreeFallEx::calc_() { botw::abi::tail_call<void>(0x021d7e44u, this); }

void FlyingCharacterFreeFallEx::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021d7df4u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0xe0);
    detail::writeField<f32>(this, 0x54, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mGravityScaleRate_s), 0x0);
    botw::abi::call<void>(0x0344a37cu, res_1, fval_3);
}

void FlyingCharacterFreeFallEx::leave_() {
    botw::abi::call<void>(0x021d7ec4u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(this, 0x54);
    botw::abi::call<void>(0x0344a37cu, res_1, fval_2);
}

BOTW_EXPORT(0x021d9148, &FlyingCharacterFreeFallEx::enter_);
BOTW_EXPORT(0x021d919c, &FlyingCharacterFreeFallEx::leave_);
BOTW_EXPORT(0x021d9144, &FlyingCharacterFreeFallEx::init_);
BOTW_EXPORT(0x021d9198, &FlyingCharacterFreeFallEx::calc_);
BOTW_EXPORT(0x021d91e0, &FlyingCharacterFreeFallEx::loadParams_);

BOTW_EXPORT(0x021d90f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d7d9cu>);
BOTW_EXPORT(0x021d9318, &FlyingCharacterFreeFallEx::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
