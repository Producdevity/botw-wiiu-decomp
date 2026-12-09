#include "Game/Actor/AI/aiCarryBox.h"

namespace uking::ai {

bool CarryBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b734u, 0x1048b738u, 0x100d8510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d84f0u>>(type);
}

BOTW_EXPORT(0x025379bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025379f8, &aiPostLeave);
BOTW_EXPORT(0x02537a08, &CarryBox::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
