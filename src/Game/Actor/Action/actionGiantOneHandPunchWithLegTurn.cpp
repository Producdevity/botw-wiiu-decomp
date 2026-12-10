// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantOneHandPunchWithLegTurn.h"

namespace uking::action {

bool GiantOneHandPunchWithLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489150u, 0x10489154u, 0x10064f8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489140u, 0x10489144u, 0x10064f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048778cu, 0x10487790u, 0x10064f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487784u, 0x10487788u, 0x10064f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10064f4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10064f3cu>>(type);
}

bool GiantOneHandPunchWithLegTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02341e40u, this, heap);
}
void GiantOneHandPunchWithLegTurn::leave_() { botw::abi::tail_call<void>(0x0234206cu, this); }

BOTW_EXPORT(0x0225ebb4, &GiantOneHandPunchWithLegTurn::init_);
BOTW_EXPORT(0x0225ec20, &GiantOneHandPunchWithLegTurn::leave_);
BOTW_EXPORT(0x0225ed3c, &GiantOneHandPunchWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
