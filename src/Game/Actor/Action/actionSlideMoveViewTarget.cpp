// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSlideMoveViewTarget.h"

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

BOTW_EXPORT(0x023e8540, &SlideMoveViewTarget::loadParams_);
BOTW_EXPORT(0x023e853c, &SlideMoveViewTarget::leave_);
BOTW_EXPORT(0x023e8834, &SlideMoveViewTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
