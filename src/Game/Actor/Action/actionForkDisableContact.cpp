// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDisableContact.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkDisableContact::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889f0u, 0x104889f4u, 0x10050020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050000u>>(type);
}

void ForkDisableContact::leave_() { botw::abi::tail_call<void>(0x021facb0u, this); }

void ForkDisableContact::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021fa874, &ForkDisableContact::enter_);
BOTW_EXPORT(0x021fad6c, &ForkDisableContact::leave_);
BOTW_EXPORT(0x021fb1ac, &ForkDisableContact::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
