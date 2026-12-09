#include "Game/Actor/AI/aiRodRoot.h"

namespace uking::ai {

bool RodRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7f0u, 0x1048d7f4u, 0x1014b8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x1014b890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014b880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014b870u>>(type);
}

BOTW_EXPORT(0x02878a38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02878a74, &aiPostLeave);
BOTW_EXPORT(0x02878b24, &RodRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
