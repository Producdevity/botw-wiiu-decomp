#include "Game/Actor/AI/aiWolfLinkAmiibo.h"

namespace uking::ai {

bool WolfLinkAmiibo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e328u, 0x1048e32cu, 0x10174ca8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10174c98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10174c88u>>(type);
}

BOTW_EXPORT(0x0298c1f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0298c22c, &aiPostLeave);
BOTW_EXPORT(0x0298c4d0, &WolfLinkAmiibo::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
