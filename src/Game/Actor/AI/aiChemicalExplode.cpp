#include "Game/Actor/AI/aiChemicalExplode.h"

namespace uking::ai {

bool ChemicalExplode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7a0u, 0x1048b7a4u, 0x100d9790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d9780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d9770u>>(type);
}

BOTW_EXPORT(0x0253cdf8, (&constructAiZero<ChemicalExplode, kAiCtor, 0x100d97d8u>));
BOTW_EXPORT(0x0253ce5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0253d11c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253d158, &aiPostLeave);
BOTW_EXPORT(0x0253d164, &ChemicalExplode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
