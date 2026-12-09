#include "Game/Actor/AI/aiWolfLinkRoot.h"

namespace uking::ai {

bool WolfLinkRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e380u, 0x1048e384u, 0x1017670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101766fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101766ecu>>(type);
}

BOTW_EXPORT(0x0299d084, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0299d0c0, &aiPostLeave);
BOTW_EXPORT(0x0299d0cc, &WolfLinkRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
