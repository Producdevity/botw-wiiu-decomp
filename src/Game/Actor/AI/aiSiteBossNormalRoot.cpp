#include "Game/Actor/AI/aiSiteBossNormalRoot.h"

namespace uking::ai {

bool SiteBossNormalRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db28u, 0x1048db2cu, 0x101570ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101570bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101570acu>>(type);
}

BOTW_EXPORT(0x028be4e8, (&constructAiZero<SiteBossNormalRoot, kAiCtor, 0x101570fcu>));
BOTW_EXPORT(0x028be5f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028be7fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028be838, &aiPostLeave);
BOTW_EXPORT(0x028be844, &SiteBossNormalRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
