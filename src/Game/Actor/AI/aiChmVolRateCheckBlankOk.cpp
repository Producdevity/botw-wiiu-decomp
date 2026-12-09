#include "Game/Actor/AI/aiChmVolRateCheckBlankOk.h"

namespace uking::ai {

bool ChmVolRateCheckBlankOk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7fcu, 0x1048b800u, 0x100da908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da8e8u>>(type);
}

BOTW_EXPORT(0x0254259c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02542f7c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02542fb8, &aiPostLeave);
BOTW_EXPORT(0x02542fc4, &ChmVolRateCheckBlankOk::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
