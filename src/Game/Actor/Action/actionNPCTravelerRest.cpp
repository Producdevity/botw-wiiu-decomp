// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTravelerRest.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct TravelerParamView {
    BOTW_PAD(0x00, 0xd0);
    be<u16> mFlags{};
};
BOTW_CHECK_OFFSET(TravelerParamView, mFlags, 0xd0);

struct TravelerSubView {
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(TravelerSubView, mFlags, 0x00);

struct TravelerActorView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mState{};
    BOTW_PAD(0x100, 0x290);
    gptr<TravelerParamView> mParam{};
    gptr<void> mEventCtrl{};
    BOTW_PAD(0x398, 0x164);
    gptr<TravelerSubView> mSub{};
};
BOTW_CHECK_OFFSET(TravelerActorView, mState, 0xfc);
BOTW_CHECK_OFFSET(TravelerActorView, mParam, 0x390);
BOTW_CHECK_OFFSET(TravelerActorView, mEventCtrl, 0x394);
BOTW_CHECK_OFFSET(TravelerActorView, mSub, 0x4fc);

struct TravelerNpcView {
    BOTW_PAD(0x00, 0xb34);
    be<u32> mNpcFlags{};
};
BOTW_CHECK_OFFSET(TravelerNpcView, mNpcFlags, 0xb34);

struct TravelerSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVptr{};
};
BOTW_CHECK_SIZE(TravelerSafeString, 0x08);

} // namespace

void NPCTravelerRest::leave_() {
    auto* actor = reinterpret_cast<TravelerActorView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(actor->mState) != 0) {
        return;
    }
    if (auto* sub = detail::ptrOf(actor->mSub);
        sub && (static_cast<u32>(sub->mFlags) & 0x20000u) != 0) {
        return;
    }
    if ((static_cast<u16>(detail::ptrOf(actor->mParam)->mFlags) & 0x20u) != 0) {
        return;
    }
    botw::abi::call<void>(0x0294c5ccu, actor, 1u);
    if (auto* npc = dynamicCastActor<TravelerNpcView, 0x104868f4u, 0x104868f8u, 0x10087778u>(
            detail::ptrOf(mActor))) {
        npc->mNpcFlags = static_cast<u32>(npc->mNpcFlags) & ~0x4000u;
    }
    botw::GuestLocal<TravelerSafeString> emptyName;
    emptyName->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100877d4u));
    emptyName->mVptr = 0x10263910u;
    auto* actor2 = reinterpret_cast<TravelerActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0370ee34u, detail::ptrOf(actor2->mEventCtrl), 59u, emptyName.ptr(), 1u);
}

void NPCTravelerRest::loadParams_() { getDynamicParam(&mIsWarpHorse_d, "IsWarpHorse"); }

bool NPCTravelerRest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489eacu, 0x10489eb0u, 0x10087748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10087728u>>(type);
}

BOTW_EXPORT(0x02333cc0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02334534, &NPCTravelerRest::leave_);
BOTW_EXPORT(0x0233463c, &NPCTravelerRest::loadParams_);
BOTW_EXPORT(0x02334a74, &NPCTravelerRest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
