// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetEnableRayHit.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct RayHitActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mPhysics{};
};
BOTW_CHECK_OFFSET(RayHitActorView, mPhysics, 0x3a0);

struct RayHitBodyView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(RayHitBodyView, mFlags, 0x50);

struct RayHitBodyListView {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<RayHitBodyView>> mBodies{};
};
BOTW_CHECK_OFFSET(RayHitBodyListView, mCount, 0x0c);
BOTW_CHECK_OFFSET(RayHitBodyListView, mBodies, 0x14);

} // namespace

void SetEnableRayHit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<RayHitActorView*>(detail::ptrOf(mActor));
    auto* name_src = botw::abi::call<const sead::SafeString*>(0x02c19610u);
    detail::vcallAt<void>(name_src, 0x04, 0x1c);
    botw::GuestLocal<sead::SafeString> name(name_src->cstr());
    if (auto* list = botw::abi::call<RayHitBodyListView*>(
            0x034bcbbcu, detail::ptrOf(actor->mPhysics), name.ptr())) {
        RayHitBodyView* body = nullptr;
        if (static_cast<u32>(list->mCount) != 0) {
            body = detail::ptrOf(detail::ptrOf(list->mBodies)[0]);
        }
        if (body) {
            body->mFlags = static_cast<u32>(body->mFlags) | 0x200u;
        }
    }
    mFlags.set(Flag_Changeable);
}

bool SetEnableRayHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4acu, 0x1048a4b0u, 0x1009a6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a68cu>>(type);
}

BOTW_EXPORT(0x023a22ec, &constructAction<SetEnableRayHit, 0x1009a6c4u>);
BOTW_EXPORT(0x023a2350, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a23ac, &SetEnableRayHit::enter_);
BOTW_EXPORT(0x023a2558, &SetEnableRayHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
