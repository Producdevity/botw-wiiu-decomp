// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDisableContactByPreAS.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkDisableContactByPreAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889f8u, 0x104889fcu, 0x10050240u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889f0u, 0x104889f4u, 0x10050230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050210u>>(type);
}

bool ForkDisableContactByPreAS::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021fa6ccu, this, heap);
}
void ForkDisableContactByPreAS::leave_() { botw::abi::tail_call<void>(0x021fad6cu, this); }

void ForkDisableContactByPreAS::calc_() {
    botw::abi::call<void>(0x021fabc4u, this);
    detail::writeField<u8>(this, 0xa8, static_cast<u8>(0u));
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x9c));
}

BOTW_EXPORT(0x021fb748, &ForkDisableContactByPreAS::calc_);
BOTW_EXPORT(0x021fb470, &ForkDisableContactByPreAS::init_);
BOTW_EXPORT(0x021fb784, &ForkDisableContactByPreAS::leave_);
BOTW_EXPORT(0x021fbc14, &ForkDisableContactByPreAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
