#include "Game/Actor/AI/aiGuardianMiniBeam.h"

namespace uking::ai {

void GuardianMiniBeam::leave_() { botw::abi::call<void>(0x028a249cu, this); }

bool GuardianMiniBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c464u, 0x1048c468u, 0x10108a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b590u, 0x1048b594u, 0x10108a1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10108a0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101089fcu>>(type);
}

void GuardianMiniBeam::loadParams_() { botw::abi::call<void>(0x028a24a0u, this); }

BOTW_EXPORT(0x026829d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028a1f14u>);
BOTW_EXPORT(0x02682b60, &GuardianMiniBeam::leave_);
BOTW_EXPORT(0x02682bf4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02682c30, &aiPostLeave);
BOTW_EXPORT(0x02682c3c, &GuardianMiniBeam::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02682b64, &GuardianMiniBeam::loadParams_);

} // namespace uking::ai
