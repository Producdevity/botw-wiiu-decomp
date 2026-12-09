#include "Game/Actor/AI/aiRemainsWaterWeakPointRoot.h"

namespace uking::ai {

bool RemainsWaterWeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d790u, 0x1048d794u, 0x10149d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10149d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10149d00u>>(type);
}

BOTW_EXPORT(0x0286bd6c, (&constructAiZero<RemainsWaterWeakPointRoot, kAiCtor, 0x10149dd4u>));
BOTW_EXPORT(0x0286bdd0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0286c980, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0286c9bc, &aiPostLeave);
BOTW_EXPORT(0x0286c9c8, &RemainsWaterWeakPointRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
