#include "Game/Actor/AI/aiSiteBossSwordRoot.h"

namespace uking::ai {

void SiteBossSwordRoot::leave_() { botw::abi::call<void>(0x028c63c0u, this); }

bool SiteBossSwordRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db98u, 0x1048db9cu, 0x1015b0b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x1015b0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b080u>>(type);
}

void SiteBossSwordRoot::loadParams_() { botw::abi::call<void>(0x028c65a8u, this); }

BOTW_EXPORT(0x028e327c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028c5388u>);
BOTW_EXPORT(0x028e3724, &SiteBossSwordRoot::leave_);
BOTW_EXPORT(0x028e398c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e39c8, &aiPostLeave);
BOTW_EXPORT(0x028e39dc, &SiteBossSwordRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028e3728, &SiteBossSwordRoot::loadParams_);

} // namespace uking::ai
