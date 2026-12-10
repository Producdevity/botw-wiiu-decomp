// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAttackPartBind.h"

namespace uking::action {

bool AttackPartBind::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048777cu, 0x10487780u, 0x1001ecccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048774cu, 0x10487750u, 0x1001ecacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487744u, 0x10487748u, 0x1001ec64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1001ec54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001ec44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001ec34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001ec24u>>(type);
}

void AttackPartBind::calc_() { botw::abi::tail_call<void>(0x020f2a8cu, this); }
void AttackPartBind::leave_() { botw::abi::tail_call<void>(0x020f2adcu, this); }

void AttackPartBind::loadParams_() {
    botw::abi::call<void>(0x020f2b3cu, this);
    getStaticParam(&mASSlot_s, "ASSlot");
}

BOTW_EXPORT(0x020f3a64, &AttackPartBind::loadParams_);
BOTW_EXPORT(0x020f3a5c, &AttackPartBind::calc_);
BOTW_EXPORT(0x020f3a60, &AttackPartBind::leave_);
BOTW_EXPORT(0x020f3e08, &AttackPartBind::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
