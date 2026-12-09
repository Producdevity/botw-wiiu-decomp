#include "Game/Actor/AI/aiWolfLinkReaction.h"

namespace uking::ai {

bool WolfLinkReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e378u, 0x1048e37cu, 0x101763e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101763d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101763c8u>>(type);
}

BOTW_EXPORT(0x0299a8e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0299b510, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0299b54c, &aiPostLeave);
BOTW_EXPORT(0x0299b728, &WolfLinkReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
