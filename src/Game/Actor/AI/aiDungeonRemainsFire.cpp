#include "Game/Actor/AI/aiDungeonRemainsFire.h"

namespace uking::ai {

bool DungeonRemainsFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb4cu, 0x1048bb48u, 0x100e543cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e542cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e541cu>>(type);
}

BOTW_EXPORT(0x02584548, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02585a8c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02585ac8, &aiPostLeave);
BOTW_EXPORT(0x02585ad4, &DungeonRemainsFire::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
