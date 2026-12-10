// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSlideMoveViewTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SlideMoveViewTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a834u, 0x1048a830u, 0x100a690cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x100a68fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a68ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a68dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a68ccu>>(type);
}

void SlideMoveViewTarget::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }

void SlideMoveViewTarget::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this);
    getStaticParam(&mASName_s, "ASName");
}

void SlideMoveViewTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023e8348u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x90);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x022f89fcu, this);
}

void SlideMoveViewTarget::calc_() {
    botw::abi::call<void>(0x023e8348u, this);
    botw::abi::call<void>(0x022f90a4u, this);
}

BOTW_EXPORT(0x023e8490, &SlideMoveViewTarget::enter_);
BOTW_EXPORT(0x023e8508, &SlideMoveViewTarget::calc_);
BOTW_EXPORT(0x023e8540, &SlideMoveViewTarget::loadParams_);
BOTW_EXPORT(0x023e853c, &SlideMoveViewTarget::leave_);
BOTW_EXPORT(0x023e8834, &SlideMoveViewTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
