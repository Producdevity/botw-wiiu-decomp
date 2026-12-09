#include "Game/Actor/AI/aiKeeseHangOnCeil.h"

namespace uking::ai {

bool KeeseHangOnCeil::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c770u, 0x1048c774u, 0x10116070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116050u>>(type);
}

BOTW_EXPORT(0x026e0d04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e0d40, &aiPostLeave);
BOTW_EXPORT(0x026e0d58, &KeeseHangOnCeil::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
