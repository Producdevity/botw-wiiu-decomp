#include "Game/Actor/AI/aiSandwormFindTarget.h"

namespace uking::ai {

bool SandwormFindTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d844u, 0x1048d840u, 0x1014cf18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014cf08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014cef8u>>(type);
}

BOTW_EXPORT(0x028826f0, (&constructAiZero<SandwormFindTarget, kAiCtor, 0x1014cfd8u>));
BOTW_EXPORT(0x028827b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02883588, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028835c4, &aiPostLeave);
BOTW_EXPORT(0x028835d0, &SandwormFindTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
