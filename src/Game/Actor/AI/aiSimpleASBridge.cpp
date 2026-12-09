#include "Game/Actor/AI/aiSimpleASBridge.h"

namespace uking::ai {

bool SimpleASBridge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da68u, 0x1048da6cu, 0x101531b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101531a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153198u>>(type);
}

BOTW_EXPORT(0x028a1d44, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a1d80, &aiPostLeave);
BOTW_EXPORT(0x028a1d8c, &SimpleASBridge::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028a1e48, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
