#include "Game/Actor/AI/aiBowEquiped.h"

namespace uking::ai {

bool BowEquiped::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6bcu, 0x1048b6c0u, 0x100d65e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d65d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d65c8u>>(type);
}

BOTW_EXPORT(0x025259c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025259fc, &aiPostLeave);
BOTW_EXPORT(0x02525a08, &BowEquiped::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
