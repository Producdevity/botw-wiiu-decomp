#include "Game/Actor/AI/aiWolfLinkGoToTarget.h"

namespace uking::ai {

void WolfLinkGoToTarget::leave_() { botw::abi::call<void>(0x026b3da4u, this); }

bool WolfLinkGoToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e350u, 0x1048e354u, 0x10175b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2b4u, 0x1048b2b8u, 0x10175b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175b08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175af8u>>(type);
}

void WolfLinkGoToTarget::loadParams_() { botw::abi::call<void>(0x026b40f0u, this); }

BOTW_EXPORT(0x029936b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026b3778u>);
BOTW_EXPORT(0x02993984, &WolfLinkGoToTarget::leave_);
BOTW_EXPORT(0x02993c00, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02993c3c, &aiPostLeave);
BOTW_EXPORT(0x02993c60, &WolfLinkGoToTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02993648, (&constructAiZero<WolfLinkGoToTarget, 0x026b3658u, 0x10175bb0u, 0x4u>));
BOTW_EXPORT(0x02993988, &WolfLinkGoToTarget::loadParams_);

} // namespace uking::ai
