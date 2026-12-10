// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantOneHandAttackWithLegTurn.h"

namespace uking::action {

bool GiantOneHandAttackWithLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489148u, 0x1048914cu, 0x10064e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489140u, 0x10489144u, 0x10064e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048778cu, 0x10487790u, 0x10064df4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487784u, 0x10487788u, 0x10064de4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10064dd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10064dc4u>>(type);
}

bool GiantOneHandAttackWithLegTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02341e40u, this, heap);
}
void GiantOneHandAttackWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02341e44u, this, params);
}
void GiantOneHandAttackWithLegTurn::calc_() { botw::abi::tail_call<void>(0x02341f0cu, this); }
void GiantOneHandAttackWithLegTurn::leave_() { botw::abi::tail_call<void>(0x0234206cu, this); }

BOTW_EXPORT(0x0225e82c, &GiantOneHandAttackWithLegTurn::init_);
BOTW_EXPORT(0x0225e830, &GiantOneHandAttackWithLegTurn::enter_);
BOTW_EXPORT(0x0225e834, &GiantOneHandAttackWithLegTurn::calc_);
BOTW_EXPORT(0x0225e838, &GiantOneHandAttackWithLegTurn::leave_);
BOTW_EXPORT(0x0225e954, &GiantOneHandAttackWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
