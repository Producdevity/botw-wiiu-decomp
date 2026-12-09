#include "Game/Actor/AI/aiGambleTreasureBoxRoot.h"

namespace uking::ai {

bool GambleTreasureBoxRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c094u, 0x1048c098u, 0x100faee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100faed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100faec8u>>(type);
}

BOTW_EXPORT(0x0262bd38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0262bd74, &aiPostLeave);
BOTW_EXPORT(0x0262bdc4, &GambleTreasureBoxRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
