#include "Game/Actor/AI/aiOctarockOptionRoot.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_SimpleLiftable(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

void OctarockOptionRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    enter_SimpleLiftable(this, params);
    if (auto* physics = rawPtr(actorView(rawPtr(mActor))->mPhysics)) {
        botw::GuestLocal<be<u32>> key0(8u);
        botw::abi::call<void>(0x034c0d48u, physics, key0.ptr());
        botw::GuestLocal<be<u32>> key1(2u);
        botw::abi::call<void>(0x034c0d48u, physics, key1.ptr());
        botw::GuestLocal<be<u32>> key2(10u);
        botw::abi::call<void>(0x034c0d48u, physics, key2.ptr());
        botw::GuestLocal<be<u32>> key3(9u);
        botw::abi::call<void>(0x034c0d48u, physics, key3.ptr());
    }
    if (*mIsResetVelocity_s != 0u) {
        botw::abi::call<void>(0x02952f04u, rawPtr(mActor), 0u, 1.0f, 5.0f);
    }
}

bool OctarockOptionRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf30u, 0x1048cf34u, 0x10134318u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x101342f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101342e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101342c8u>>(type);
}

BOTW_EXPORT(0x027da82c, &OctarockOptionRoot::enter_);
BOTW_EXPORT(0x027dade8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027dae24, &aiPostLeave);
BOTW_EXPORT(0x027dae34, &OctarockOptionRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
