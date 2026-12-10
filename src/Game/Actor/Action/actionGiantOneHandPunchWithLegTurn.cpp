// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantOneHandPunchWithLegTurn.h"

#include "Game/Actor/Action/actionCommon.h"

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

void GiantOneHandPunchWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02341e44u, this);
    botw::abi::call<void>(0x02b2c854u, detail::fieldPtr(this, 0x1b0));
}

void GiantOneHandPunchWithLegTurn::calc_() {
    botw::abi::call<void>(0x02341f0cu, this);
    botw::abi::call<void>(0x02b2ca04u, detail::fieldPtr(this, 0x1b0));
}

BOTW_EXPORT(0x0225ebb8, &GiantOneHandPunchWithLegTurn::enter_);
BOTW_EXPORT(0x0225ebec, &GiantOneHandPunchWithLegTurn::calc_);
BOTW_EXPORT(0x0225ebb4, &GiantOneHandPunchWithLegTurn::init_);
BOTW_EXPORT(0x0225ec20, &GiantOneHandPunchWithLegTurn::leave_);
BOTW_EXPORT(0x0225ed3c, &GiantOneHandPunchWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
