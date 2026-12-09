#include "Game/Actor/AI/aiRailMoveObject.h"

namespace uking::ai {

bool RailMoveObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5f8u, 0x1048d5fcu, 0x101442b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101442a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144290u>>(type);
}

BOTW_EXPORT(0x0284739c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028473d8, &aiPostLeave);
BOTW_EXPORT(0x028473e4, &RailMoveObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028474a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
