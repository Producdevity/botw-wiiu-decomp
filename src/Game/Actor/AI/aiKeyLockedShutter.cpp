#include "Game/Actor/AI/aiKeyLockedShutter.h"

namespace uking::ai {

bool KeyLockedShutter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c79cu, 0x1048c7a0u, 0x10116cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116cd0u>>(type);
}

BOTW_EXPORT(0x026e55e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e561c, &aiPostLeave);
BOTW_EXPORT(0x026e562c, &KeyLockedShutter::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
