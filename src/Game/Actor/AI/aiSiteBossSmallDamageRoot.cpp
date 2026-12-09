#include "Game/Actor/AI/aiSiteBossSmallDamageRoot.h"

namespace uking::ai {

bool SiteBossSmallDamageRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db58u, 0x1048db5cu, 0x101590f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101590e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101590d0u>>(type);
}

BOTW_EXPORT(0x028cf10c, (&constructAiZero<SiteBossSmallDamageRoot, kAiCtor, 0x10159128u>));
BOTW_EXPORT(0x028cf170, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028cf398, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028cf3d4, &aiPostLeave);
BOTW_EXPORT(0x028cf3e0, &SiteBossSmallDamageRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
