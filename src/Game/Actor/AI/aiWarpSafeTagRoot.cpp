#include "Game/Actor/AI/aiWarpSafeTagRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void WarpSafeTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag3d = 0;
    mField20 = 0.0f;
    mFlag3c = 0;
    mField24 = 0.0f;
    mFlag3e = 0;
    virtualCall<void>(rawPtr(mActor), 0x0e8u, 106u);
}

bool WarpSafeTagRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1e0u, 0x1048e1e4u, 0x1016fe6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016fe5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016fe4cu>>(type);
}

BOTW_EXPORT(0x02969e54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02969eb8, &WarpSafeTagRoot::enter_);
BOTW_EXPORT(0x0296a664, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296a6a0, &aiPostLeave);
BOTW_EXPORT(0x0296a6ac, &WarpSafeTagRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
