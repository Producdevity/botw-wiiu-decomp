// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmFlyMove.h"

namespace uking::action {

bool SwarmFlyMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa48u, 0x1048aa4cu, 0x100abf70u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x100abf60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100abf50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100abf40u>>(type);
}

bool SwarmFlyMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021da624u, this, heap);
}
void SwarmFlyMove::leave_() { botw::abi::tail_call<void>(0x021db090u, this); }

BOTW_EXPORT(0x02409a08, &SwarmFlyMove::init_);
BOTW_EXPORT(0x0240a10c, &SwarmFlyMove::leave_);
BOTW_EXPORT(0x0240a50c, &SwarmFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
