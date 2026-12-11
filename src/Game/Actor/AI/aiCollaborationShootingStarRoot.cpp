#include "Game/Actor/AI/aiCollaborationShootingStarRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void CollaborationShootingStarRoot::loadParams_() {
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x100dd094u>("CollaboShootingStarId"));
    botw::abi::call<void>(0x030ea11cu, this, &mStarIdPtr20, key.ptr());
    sead::SafeString* s = rawPtr(mStarIdPtr20);
    virtualCall<void>(s, 0x4u, 2);
    botw::GuestLocal<sead::SafeString> tmp(s->cstr());
    botw::abi::call<void>(0x030b0cb8u, &mStarIdStr28, tmp.ptr());
    virtualCall<void>(tmp.ptr(), 0x4u, 2);
    mStarIdHash24 = botw::abi::call<u32>(0x030c5d30u, tmp->cstr());
}

bool CollaborationShootingStarRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8c8u, 0x1048b8ccu, 0x100dd024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dd014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dd004u>>(type);
}

BOTW_EXPORT(0x0254f9a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0254fee0, &CollaborationShootingStarRoot::loadParams_);
BOTW_EXPORT(0x02550204, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02550240, &aiPostLeave);
BOTW_EXPORT(0x0255024c, &CollaborationShootingStarRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
