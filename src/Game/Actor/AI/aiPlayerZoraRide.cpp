#include "Game/Actor/AI/aiPlayerZoraRide.h"

namespace uking::ai {

bool PlayerZoraRide::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool PlayerZoraRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049023cu, 0x10491284u, 0x101e2660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e2650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e2640u>>(type);
}

BOTW_EXPORT(0x02d30ac4, &PlayerZoraRide::isChangeable);
BOTW_EXPORT(0x02d3179c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d317d8, &aiPostLeave);
BOTW_EXPORT(0x02d317e4, &PlayerZoraRide::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
