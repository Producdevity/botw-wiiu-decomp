#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiAppearFromTargetFrontAfterChase.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void AppearFromTargetFrontAfterChase::leave_() {
    botw::abi::call<void>(0x0339bd58u, rawPtr(mActor));
    botw::abi::call<void>(0x02c1a75cu, rawPtr(mActor));
    auto* flags = &actorView(rawPtr(mActor))->mActorFlags2;
    *flags = static_cast<u32>(*flags) & ~0x20u;
    auto* xlink = rawPtr(actorState(rawPtr(mActor))->mXLink);
    xlink->mFlags = static_cast<u32>(xlink->mFlags) | 0x80000u;
    botw::abi::call<void>(0x02953114u, rawPtr(mActor), 1u);
    botw::abi::call<void>(0x024e1094u, this);
}

bool AppearFromTargetFrontAfterChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b37cu, 0x1048b378u, 0x100cbd08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b36cu, 0x1048b368u, 0x100cbcf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cbce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cbcd8u>>(type);
}

BOTW_EXPORT(0x024e1db8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024df7dcu>);
BOTW_EXPORT(0x024e24a4, &AppearFromTargetFrontAfterChase::leave_);
BOTW_EXPORT(0x024e293c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e2978, &aiPostLeave);
BOTW_EXPORT(0x024e2994, &AppearFromTargetFrontAfterChase::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
