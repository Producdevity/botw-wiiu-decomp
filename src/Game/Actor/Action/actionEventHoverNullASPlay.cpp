// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventHoverNullASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventHoverNullASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883b4u, 0x104883b8u, 0x1003e824u>,
        sead::RuntimeTypeInfo::TypeNode<0x104883acu, 0x104883b0u, 0x1003e814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003e804u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003e7f4u>>(type);
}

bool EventHoverNullASPlay::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021aac2cu, this, heap);
}
void EventHoverNullASPlay::calc_() { botw::abi::tail_call<void>(0x021aaca8u, this); }
void EventHoverNullASPlay::loadParams_() { botw::abi::tail_call<void>(0x021aad14u, this); }

void EventHoverNullASPlay::leave_() {
    botw::abi::call<void>(0x02b616f0u, detail::fieldPtr(this, 0x28), detail::ptrOf(mActor));
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x28), res_1);
    botw::abi::call<void>(0x021aad10u, this);
}

BOTW_EXPORT(0x021a7418, &EventHoverNullASPlay::leave_);
BOTW_EXPORT(0x021a73c4, &EventHoverNullASPlay::init_);
BOTW_EXPORT(0x021a7414, &EventHoverNullASPlay::calc_);
BOTW_EXPORT(0x021a7474, &EventHoverNullASPlay::loadParams_);
BOTW_EXPORT(0x021a7558, &EventHoverNullASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
