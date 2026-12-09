// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionVacuumedItemShootToTarget.h"

namespace uking::action {

bool VacuumedItemShootToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048add4u, 0x1048add8u, 0x100b6974u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100b6964u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100b6954u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b6944u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b6934u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b6924u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b6914u>>(type);
}

void VacuumedItemShootToTarget::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

BOTW_EXPORT(0x02444f50, &VacuumedItemShootToTarget::leave_);
BOTW_EXPORT(0x024450d8, &VacuumedItemShootToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
