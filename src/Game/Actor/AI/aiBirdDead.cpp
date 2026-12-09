#include "Game/Actor/AI/aiBirdDead.h"

namespace uking::ai {

bool BirdDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b63cu, 0x1048b640u, 0x100d4a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d4a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d4a50u>>(type);
}

BOTW_EXPORT(0x02513a74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02513da8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02513de4, &aiPostLeave);
BOTW_EXPORT(0x02513df0, &BirdDead::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
