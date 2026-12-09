#include "Game/Actor/AI/aiWolfLinkLeadToTarget.h"

namespace uking::ai {

void WolfLinkLeadToTarget::leave_() { botw::abi::call<void>(0x0272a878u, this); }

bool WolfLinkLeadToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e368u, 0x1048e36cu, 0x10175d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c928u, 0x1048c92cu, 0x10175d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175d58u>>(type);
}

void WolfLinkLeadToTarget::loadParams_() { botw::abi::call<void>(0x0272a87cu, this); }

BOTW_EXPORT(0x02993e90, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02729a94u>);
BOTW_EXPORT(0x02994138, &WolfLinkLeadToTarget::leave_);
BOTW_EXPORT(0x029943b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029943f0, &aiPostLeave);
BOTW_EXPORT(0x029943fc, &WolfLinkLeadToTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0299413c, &WolfLinkLeadToTarget::loadParams_);

} // namespace uking::ai
