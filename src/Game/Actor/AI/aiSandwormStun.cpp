#include "Game/Actor/AI/aiSandwormStun.h"

namespace uking::ai {

bool SandwormStun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d8a0u, 0x1048d8a4u, 0x1014e818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014e808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014e7f8u>>(type);
}

BOTW_EXPORT(0x0288c6cc, (&constructAiZero<SandwormStun, kAiCtor, 0x1014e848u>));
BOTW_EXPORT(0x0288c730, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0288ca0c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288ca48, &aiPostLeave);
BOTW_EXPORT(0x0288ca54, &SandwormStun::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
