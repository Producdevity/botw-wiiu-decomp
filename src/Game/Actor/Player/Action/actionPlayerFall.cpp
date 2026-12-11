// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerFall.h"

#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct PlayerFallActorView {
    BOTW_PAD(0x00, 0x840);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x234c - 0x844);
    u8 mLandHandle[4];
};
BOTW_CHECK_OFFSET(PlayerFallActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(PlayerFallActorView, mLandHandle, 0x234c);

} // namespace

void PlayerFall::leave_() {
    auto* player = reinterpret_cast<PlayerFallActorView*>(detail::ptrOf(mActor));
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x02000000u;
    if (detail::vcallAt<u32>(player, 0xe8, 0x614) == 0)
        return;
    auto* found = botw::abi::call<ksys::act::Actor*>(0x0378de50u, player->mLandHandle, 0, 0);
    if (auto* target = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101cea90u>(found)) {
        botw::abi::call<void>(0x0378a24cu, target, 0);
    }
}

void PlayerFall::loadParams_() {
    getStaticParam(&mNoClimbTime_s, "NoClimbTime");
    getStaticParam(&mNoClimbTimeTired_s, "NoClimbTimeTired");
    getStaticParam(&mNoDispDisableAppTime_s, "NoDispDisableAppTime");
}

bool PlayerFall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe68u, 0x10490edcu, 0x101ceab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ceaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cea80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cea70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cea60u>>(type);
}

bool PlayerFall::isChangeable() const { return true; }

BOTW_EXPORT(0x02c8d5f4, &PlayerFall::leave_);
BOTW_EXPORT(0x02c8d6c4, &PlayerFall::loadParams_);

BOTW_EXPORT(0x02c8da10, &PlayerFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8db50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c8dba4, &PlayerFall::isChangeable);

} // namespace uking::action
