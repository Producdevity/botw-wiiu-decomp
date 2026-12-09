#include "Game/Actor/AI/aiGuardianMiniRangeKeepMove.h"

namespace uking::ai {

void GuardianMiniRangeKeepMove::leave_() { botw::abi::call<void>(0x025daec8u, this); }

bool GuardianMiniRangeKeepMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianMiniRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c434u, 0x1048c438u, 0x1010a890u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x1010a880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a860u>>(type);
}

void GuardianMiniRangeKeepMove::loadParams_() { botw::abi::call<void>(0x025daeccu, this); }

BOTW_EXPORT(0x0268f270, &GuardianMiniRangeKeepMove::leave_);
BOTW_EXPORT(0x0268f6fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0268f738, &aiPostLeave);
BOTW_EXPORT(0x0268f744, &GuardianMiniRangeKeepMove::isChangeable);
BOTW_EXPORT(0x0268f7a0, &GuardianMiniRangeKeepMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0268f274, &GuardianMiniRangeKeepMove::loadParams_);

} // namespace uking::ai
