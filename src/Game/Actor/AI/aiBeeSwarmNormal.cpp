#include "Game/Actor/AI/aiBeeSwarmNormal.h"

namespace uking::ai {

bool BeeSwarmNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5f8u, 0x1048b5fcu, 0x100d3c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100d3c08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3be8u>>(type);
}

void BeeSwarmNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x0250efe4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250f020, &aiPostLeave);
BOTW_EXPORT(0x0250f04c, &BeeSwarmNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0250e8c8, &BeeSwarmNormal::loadParams_);

} // namespace uking::ai
