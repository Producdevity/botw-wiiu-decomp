#include "Game/Actor/AI/aiMagnetglove.h"

namespace uking::ai {

bool Magnetglove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cbe8u, 0x1048cbecu, 0x10125f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10125f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10125f4cu>>(type);
}

BOTW_EXPORT(0x0275d0f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275d12c, &aiPostLeave);
BOTW_EXPORT(0x0275d138, &Magnetglove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
