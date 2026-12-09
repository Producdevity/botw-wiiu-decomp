#include "Game/Actor/AI/aiRailMoveObjectOneWay.h"

namespace uking::ai {

bool RailMoveObjectOneWay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d600u, 0x1048d604u, 0x101444c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101444b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101444a8u>>(type);
}

BOTW_EXPORT(0x028475dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0284872c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02848768, &aiPostLeave);
BOTW_EXPORT(0x02848774, &RailMoveObjectOneWay::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
