// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPullSword.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PlayerPullSwordActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModelBind{};
    BOTW_PAD(0x398, 0x4a8);
    be<u32> mFlags840{};
};
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mModelBind, 0x394);
BOTW_CHECK_OFFSET(PlayerPullSwordActorView, mFlags840, 0x840);

struct PullSwordCameraSubView {
    BOTW_PAD(0x00, 0x3c);
    be<u8> mEnabled{};
};
BOTW_CHECK_OFFSET(PullSwordCameraSubView, mEnabled, 0x3c);

struct PullSwordEnvMgrView {
    BOTW_PAD(0x00, 0x175d0);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(PullSwordEnvMgrView, mFlags, 0x175d0);

} // namespace

void PlayerPullSword::leave_() {
    auto* player = reinterpret_cast<PlayerPullSwordActorView*>(detail::ptrOf(mActor));
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x10000000u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x20000000u;
    if (static_cast<s8>(mPullState) != 6) {
        botw::abi::call<void>(0x0200848cu, player, 3);
        auto* cam_sub = detail::vcallAt<PullSwordCameraSubView*>(player, 0xe8, 0x314);
        cam_sub->mEnabled = 1;
        botw::abi::call<void>(0x0370e02cu, detail::ptrOf(player->mModelBind));
    }
    auto* env = detail::readGlobalPtr<PullSwordEnvMgrView>(0x1046d3acu);
    if ((static_cast<u32>(env->mFlags) & 0x40u) == 0) {
        void* mgr = detail::readGlobalPtr(0x104640d8u);
        botw::GuestLocal<be<s32>> flag(1);
        botw::abi::call<void>(0x02de367cu, mgr, flag.ptr());
    }
}

void PlayerPullSword::loadParams_() {
    getStaticParam(&mLifeDecInterval1_s, "LifeDecInterval1");
    getStaticParam(&mLifeDecInterval2_s, "LifeDecInterval2");
    getStaticParam(&mLifeDecInterval3_s, "LifeDecInterval3");
    getStaticParam(&mLifeDecInterval4_s, "LifeDecInterval4");
    getStaticParam(&mLifeDecInterval5_s, "LifeDecInterval5");
    getStaticParam(&mInterruptInterval_s, "InterruptInterval");
    getStaticParam(&mSuccessLife_s, "SuccessLife");
}

bool PlayerPullSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffd0u, 0x10491070u, 0x101d59d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d59c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5974u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5964u>>(type);
}

bool PlayerPullSword::isChangeable() const { return false; }

BOTW_EXPORT(0x02cbf044, &PlayerPullSword::leave_);
BOTW_EXPORT(0x02cbf100, &PlayerPullSword::loadParams_);

BOTW_EXPORT(0x02cbfcb0, &PlayerPullSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cbfdf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cbfe44, &PlayerPullSword::isChangeable);

} // namespace uking::action
