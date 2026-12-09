#include "Game/Actor/AI/aiSiteBossThrowIceRoot.h"

namespace uking::ai {

bool SiteBossThrowIceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dbb4u, 0x1048dbb0u, 0x1015b700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b6f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b6e0u>>(type);
}

BOTW_EXPORT(0x028e5950, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028e70dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e7118, &aiPostLeave);
BOTW_EXPORT(0x028e7124, &SiteBossThrowIceRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
