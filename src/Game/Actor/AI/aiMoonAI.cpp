#include "Game/Actor/AI/aiMoonAI.h"

namespace uking::ai {

bool MoonAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccb4u, 0x1048ccb8u, 0x10128f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10128f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10128f60u>>(type);
}

BOTW_EXPORT(0x02769e3c, (&constructAiZero<MoonAI, kAiCtor, 0x10128fb8u>));
BOTW_EXPORT(0x0276a0c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0276a104, &aiPostLeave);
BOTW_EXPORT(0x0276a110, &MoonAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0276a1cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
