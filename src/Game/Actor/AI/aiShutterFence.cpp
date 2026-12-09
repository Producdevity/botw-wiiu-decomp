#include "Game/Actor/AI/aiShutterFence.h"

namespace uking::ai {

bool ShutterFence::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da58u, 0x1048da5cu, 0x10152e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152decu>>(type);
}

BOTW_EXPORT(0x028a0cd8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a1228, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a1264, &aiPostLeave);
BOTW_EXPORT(0x028a1270, &ShutterFence::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
