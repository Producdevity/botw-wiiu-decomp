#include "Game/Actor/AI/aiPullOutTree.h"

namespace uking::ai {

bool PullOutTree::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5e0u, 0x1048d5e4u, 0x10143f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143f40u>>(type);
}

BOTW_EXPORT(0x02845ca4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02845ce0, &aiPostLeave);
BOTW_EXPORT(0x02845cf0, &PullOutTree::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
