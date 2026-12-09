#include "Game/Actor/AI/aiGuardianMiniGuardSelect.h"

namespace uking::ai {

bool GuardianMiniGuardSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4bcu, 0x1048c4c0u, 0x1010a258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a238u>>(type);
}

bool GuardianMiniGuardSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool GuardianMiniGuardSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool GuardianMiniGuardSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0268ca4c, (&constructAiZero<GuardianMiniGuardSelect, kAiCtor, 0x1010a320u>));
BOTW_EXPORT(0x0268cad8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0268d1e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0268d21c, &aiPostLeave);
BOTW_EXPORT(0x0268d228, &GuardianMiniGuardSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268d2e4, &GuardianMiniGuardSelect::isChangeable);
BOTW_EXPORT(0x0268d320, &GuardianMiniGuardSelect::isFailed);
BOTW_EXPORT(0x0268d35c, &GuardianMiniGuardSelect::isFinished);

} // namespace uking::ai
