#include "Game/Actor/AI/aiChmVolRateCheck.h"

namespace uking::ai {

bool ChmVolRateCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7f4u, 0x1048b7f8u, 0x100da748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da728u>>(type);
}

BOTW_EXPORT(0x025419a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02542368, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025423a4, &aiPostLeave);
BOTW_EXPORT(0x025423b0, &ChmVolRateCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
