#include "Game/Actor/AI/aiChangeWindTagRoot.h"

namespace uking::ai {

bool ChangeWindTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b768u, 0x1048b76cu, 0x100d8cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d8cb0u>>(type);
}

BOTW_EXPORT(0x02539174, (&constructAiZero<ChangeWindTagRoot, kAiCtor, 0x100d8d00u>));
BOTW_EXPORT(0x025391e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025393ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02539428, &aiPostLeave);
BOTW_EXPORT(0x02539434, &ChangeWindTagRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
