// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDropCreateForReplace.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct DropActorView {
    BOTW_PAD(0x00, 0x64);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(DropActorView, mFlags, 0x64);

struct DropStateView {
    be<s32> mState{};
};
BOTW_CHECK_OFFSET(DropStateView, mState, 0x00);

struct DropCtrlView {
    BOTW_PAD(0x00, 0x04);
    be<s32> mTimer{};
};
BOTW_CHECK_OFFSET(DropCtrlView, mTimer, 0x04);

} // namespace

void DropCreateForReplace::calc_() {
    auto* actor = detail::ptrOf(mActor);
    auto* dropState = detail::vcallAt<DropStateView*>(actor, 0xe8, 0x434);
    if (!dropState) {
        return;
    }
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0) {
        return;
    }
    auto* actorView = reinterpret_cast<DropActorView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(actorView->mFlags) & 1u) != 0) {
        return;
    }
    if (static_cast<s32>(dropState->mState) == 2 || static_cast<s32>(dropState->mState) == 1) {
        return;
    }
    if (auto* mgr =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046ca70u)));
        mgr && botw::abi::call<u32>(0x0310bf78u, mgr, detail::ptrOf(mActor)) != 0) {
        auto* ctrl = detail::vcallAt<DropCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x43c);
        ctrl->mTimer = 0;
    }
    dropState->mState = 1;
}

bool DropCreateForReplace::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488040u, 0x10488044u, 0x1003507cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003506cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003505cu>>(type);
}

BOTW_EXPORT(0x0217071c, &constructAction<DropCreateForReplace, 0x10035094u>);
BOTW_EXPORT(0x02170780, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021707e0, &DropCreateForReplace::calc_);
BOTW_EXPORT(0x021709bc, &DropCreateForReplace::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
