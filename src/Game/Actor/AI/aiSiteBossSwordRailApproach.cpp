#include "Game/Actor/AI/aiSiteBossSwordRailApproach.h"

namespace uking::ai {

void SiteBossSwordRailApproach::leave_() { botw::abi::call<void>(0x028dab84u, this); }

bool SiteBossSwordRailApproach::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db90u, 0x1048db94u, 0x1015af14u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d350u, 0x1048d354u, 0x1015af04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015aef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015aee4u>>(type);
}

BOTW_EXPORT(0x028e2a50, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028da320u>);
BOTW_EXPORT(0x028e2b54, &SiteBossSwordRailApproach::leave_);
BOTW_EXPORT(0x028e30cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e3108, &aiPostLeave);
BOTW_EXPORT(0x028e311c, &SiteBossSwordRailApproach::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
