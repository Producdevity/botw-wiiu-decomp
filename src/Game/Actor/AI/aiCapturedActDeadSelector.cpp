#include "Game/Actor/AI/aiCapturedActDeadSelector.h"

namespace uking::ai {

bool CapturedActDeadSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b71cu, 0x1048b720u, 0x100d7b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d7b58u>>(type);
}

BOTW_EXPORT(0x02532b5c, (&constructAiZero<CapturedActDeadSelector, kAiCtor, 0x100d7bc8u>));
BOTW_EXPORT(0x02532bcc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02532de8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02532e24, &aiPostLeave);
BOTW_EXPORT(0x02532e30, &CapturedActDeadSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
