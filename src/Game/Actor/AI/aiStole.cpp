#include "Game/Actor/AI/aiStole.h"

namespace uking::ai {

bool Stole::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dca4u, 0x1048dca8u, 0x1015f2e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015f2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015f2c8u>>(type);
}

BOTW_EXPORT(0x028ffb9c, (&constructAiZero<Stole, kAiCtor, 0x1015f308u>));
BOTW_EXPORT(0x028ffd40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028ffd7c, &aiPostLeave);
BOTW_EXPORT(0x028ffd88, &Stole::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028ffe44, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
