// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokFlowerAppear.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct RigidBodyFlagView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(RigidBodyFlagView, mFlags, 0x50);

struct KorokActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<RigidBodyFlagView> mRigidBody0;
    gptr<RigidBodyFlagView> mRigidBody1;
    BOTW_PAD(0xfc, 0x268);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(KorokActorView, mRigidBody0, 0xf4);
BOTW_CHECK_OFFSET(KorokActorView, mRigidBody1, 0xf8);
BOTW_CHECK_OFFSET(KorokActorView, mFlags, 0x364);

} // namespace

void KorokFlowerAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = reinterpret_cast<KorokActorView*>(detail::ptrOf(mActor));
    actor->mFlags = static_cast<u32>(actor->mFlags) & ~0x20u;

    auto* rb0 = detail::ptrOf(actor->mRigidBody0);
    auto* rb1 = detail::ptrOf(actor->mRigidBody1);
    if (rb0 != nullptr && rb1 != nullptr) {
        botw::abi::call<void>(0x0348799cu, rb0);
        rb0->mFlags = static_cast<u32>(rb0->mFlags) & ~0x200u;
        botw::abi::call<void>(0x0348799cu, rb1);
        rb1->mFlags = static_cast<u32>(rb1->mFlags) & ~0x200u;
    }

    mFlags.set(0x04);
    botw::abi::call<void>(0x030ea2ccu, this);
}

bool KorokFlowerAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489860u, 0x10489864u, 0x10075e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075e6cu>>(type);
}

BOTW_EXPORT(0x022c838c, &constructAction<KorokFlowerAppear, 0x10075ea4u>);
BOTW_EXPORT(0x022c83f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c844c, &KorokFlowerAppear::enter_);
BOTW_EXPORT(0x022c85f0, &KorokFlowerAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
