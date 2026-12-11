// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDemoWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct PlayerDemoWaitActorView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
};
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerDemoWaitActorView, mFlags8e4, 0x8e4);

} // namespace

void PlayerDemoWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 prevState = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerDemoWaitActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 1u;
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x200u;
    p->mFlags8e4 = static_cast<u32>(p->mFlags8e4) | 0x40u;
    if (prevState != 0) {
        p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x400u;
    }
    if (botw::abi::call<u32>(0x02d33884u, p) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca18u), 1u, -1.0f);
    } else if (detail::vcallAt<u32>(p, 0xe8, 0x58c) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca0cu), 1u, -1.0f);
    } else if (detail::vcallAt<u32>(p, 0xe8, 0x5e4) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca28u), 0u, -1.0f);
    } else {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cca34u), 0u, -1.0f);
    }
    detail::setFinished(this);
}

bool PlayerDemoWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fec4u, 0x10490f68u, 0x101cc9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cc9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cc9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc9b8u>>(type);
}

BOTW_EXPORT(0x02c7de38, &PlayerDemoWait::enter_);
BOTW_EXPORT(0x02c7e6c4, &PlayerDemoWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7e804, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c7ddd4, &constructActionWithPad<PlayerDemoWait, 0x101cca7cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
