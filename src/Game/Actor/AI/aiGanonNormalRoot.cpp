#include "Game/Actor/AI/aiGanonNormalRoot.h"

namespace uking::ai {

bool GanonNormalRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c158u, 0x1048c15cu, 0x100fe540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fe530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fe520u>>(type);
}

BOTW_EXPORT(0x0264484c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02644888, &aiPostLeave);
BOTW_EXPORT(0x02644894, &GanonNormalRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
