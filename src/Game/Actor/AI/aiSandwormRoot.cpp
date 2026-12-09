#include "Game/Actor/AI/aiSandwormRoot.h"

namespace uking::ai {

bool SandwormRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d880u, 0x1048d884u, 0x1014e138u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014e0d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014e0c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014e0b0u>>(type);
}

BOTW_EXPORT(0x0288a3cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288a408, &aiPostLeave);
BOTW_EXPORT(0x0288a580, &SandwormRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
