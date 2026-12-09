#include "Game/Actor/AI/aiReuseBulletPartsRoot.h"

namespace uking::ai {

bool ReuseBulletPartsRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c278u, 0x1048c27cu, 0x1014b154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014b144u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014b134u>>(type);
}

BOTW_EXPORT(0x02875228, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02875264, &aiPostLeave);
BOTW_EXPORT(0x02875274, &ReuseBulletPartsRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
