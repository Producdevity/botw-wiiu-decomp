#include "Game/Actor/AI/aiBattleBgmRequestFinishTag.h"

namespace uking::ai {

bool BattleBgmRequestFinishTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049015cu, 0x10492950u, 0x1029c85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029c84cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029c83cu>>(type);
}

BOTW_EXPORT(0x03271890, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x03271a38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03271a74, &aiPostLeave);
BOTW_EXPORT(0x03271a80, &BattleBgmRequestFinishTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
