#include "Game/Actor/AI/aiPlayerNavDestinationMove.h"

namespace uking::ai {

bool PlayerNavDestinationMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490210u, 0x104911b8u, 0x101dfb3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dfb2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dfb1cu>>(type);
}

BOTW_EXPORT(0x02d08fa0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d0a01c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d0a058, &aiPostLeave);
BOTW_EXPORT(0x02d0a064, &PlayerNavDestinationMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
