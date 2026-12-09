#include "Game/Actor/AI/aiRopeRoot.h"

namespace uking::ai {

bool RopeRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7f8u, 0x1048d7fcu, 0x1014bbecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014bbdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014bbccu>>(type);
}

BOTW_EXPORT(0x0287900c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02879048, &aiPostLeave);
BOTW_EXPORT(0x02879054, &RopeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
