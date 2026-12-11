// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreezedInIce.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct FreezedSub388View {
    BOTW_PAD(0x00, 0x54);
    be<u8> mFlag54{};
};
BOTW_CHECK_OFFSET(FreezedSub388View, mFlag54, 0x54);

struct FreezedSub398View {
    BOTW_PAD(0x00, 0x90);
    be<u32> mFlags90{};
};
BOTW_CHECK_OFFSET(FreezedSub398View, mFlags90, 0x90);

struct FreezedSub3a0View {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags10{};
};
BOTW_CHECK_OFFSET(FreezedSub3a0View, mFlags10, 0x10);

struct FreezedActorView {
    BOTW_PAD(0x00, 0x388);
    gptr<FreezedSub388View> mSub388{};
    BOTW_PAD(0x38c, 0xc);
    gptr<FreezedSub398View> mSub398{};
    BOTW_PAD(0x39c, 0x4);
    gptr<FreezedSub3a0View> mSub3a0{};
};
BOTW_CHECK_OFFSET(FreezedActorView, mSub388, 0x388);
BOTW_CHECK_OFFSET(FreezedActorView, mSub398, 0x398);
BOTW_CHECK_OFFSET(FreezedActorView, mSub3a0, 0x3a0);

} // namespace

void FreezedInIce::leave_() {
    auto* actor = reinterpret_cast<FreezedActorView*>(detail::ptrOf(mActor));
    if (auto* sub3a0 = detail::ptrOf(actor->mSub3a0)) {
        sub3a0->mFlags10 = static_cast<u32>(sub3a0->mFlags10) & 0xfffdffffu;
        botw::abi::call<void>(0x034c0a20u, sub3a0);
    }
    if (auto* unit = detail::vcallAt<void*>(actor, 0xe8, 0x16c)) {
        auto* mgr =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046fe50u)));
        botw::abi::call<void>(0x03478da0u, mgr, unit);
    }
    botw::abi::call<void>(0x0339db2cu, actor);
    auto* actor2 = reinterpret_cast<FreezedActorView*>(detail::ptrOf(mActor));
    if (auto* sub398 = detail::ptrOf(actor2->mSub398)) {
        sub398->mFlags90 = static_cast<u32>(sub398->mFlags90) & 0xfffff7ffu;
    }
    auto* actor3 = reinterpret_cast<FreezedActorView*>(detail::ptrOf(mActor));
    if (auto* sub388 = detail::ptrOf(actor3->mSub388)) {
        sub388->mFlag54 = 0;
    }
}

bool FreezedInIce::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ed4u, 0x10488ed8u, 0x1029ae78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029ae68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029ae58u>>(type);
}

BOTW_EXPORT(0x03269c7c, &constructAction<FreezedInIce, 0x1029aea4u>);
BOTW_EXPORT(0x03269e08, &FreezedInIce::leave_);
BOTW_EXPORT(0x03269fb8, &FreezedInIce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0326a074, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
