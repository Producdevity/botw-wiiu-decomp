#include "Game/Actor/AI/aiSiteBossLswordTornadoRoot.h"

namespace uking::ai {

bool SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db24u, 0x1048db20u, 0x10156d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156d48u>>(type);
}

BOTW_EXPORT(0x028be3dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028be418, &aiPostLeave);
BOTW_EXPORT(0x028be424, &SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
