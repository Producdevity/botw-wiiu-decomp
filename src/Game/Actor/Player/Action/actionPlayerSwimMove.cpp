// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PlayerSwimActorView {
    BOTW_PAD(0x00, 0x840);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x98);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x9b4);
    gptr<void> mEquipMgr{};
    BOTW_PAD(0x129c, 0x320);
    u8 mSwimCtrl[0xd8]{};
    be<u32> mAnimState1694{};
};
BOTW_CHECK_OFFSET(PlayerSwimActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mEquipMgr, 0x1298);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mSwimCtrl, 0x15bc);
BOTW_CHECK_OFFSET(PlayerSwimActorView, mAnimState1694, 0x1694);

} // namespace

void PlayerSwimMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<PlayerSwimActorView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x400u;
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x10u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x200u;
    auto* p = reinterpret_cast<PlayerSwimActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02de4280u, detail::ptrOf(p->mEquipMgr), 13u) == 0 ||
        detail::vcallAt<u32>(p, 0xe8, 0x654) != 0 ||
        (static_cast<u32>(p->mFlags840) & 0x2000u) != 0 ||
        detail::vcallAt<u32>(p, 0xe8, 0x594) != 0) {
        botw::GuestLocal<be<u32>> animState;
        auto* a = detail::ptrOf(mActor);
        auto* animField = &reinterpret_cast<PlayerSwimActorView*>(a)->mAnimState1694;
        botw::abi::call<void>(0x02d5a5d8u, a, animState.ptr());
        *animField = *animState;
    }
    botw::GuestLocal<be<u32>> swimState;
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), swimState.ptr());
    auto* a2 = reinterpret_cast<PlayerSwimActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x02650b90u, a2->mSwimCtrl, 0u, static_cast<u32>(*swimState), 0u);
}

void PlayerSwimMove::loadParams_() {
    getStaticParam(&mMaxSpeedF_s, "MaxSpeedF");
    getStaticParam(&mMaxSpeedS_s, "MaxSpeedS");
    getStaticParam(&mMaxSpeedB_s, "MaxSpeedB");
    getStaticParam(&mMaxSpeedDash_s, "MaxSpeedDash");
    getStaticParam(&mEnergyMove_s, "EnergyMove");
    getStaticParam(&mEnergyDash_s, "EnergyDash");
    getStaticParam(&mDecSpeedRate_s, "DecSpeedRate");
}

bool PlayerSwimMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490074u, 0x10491110u, 0x101da960u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101da950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101da940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101da930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101da920u>>(type);
}

bool PlayerSwimMove::isChangeable() const { return true; }

void PlayerSwimMove::leave_() {}

BOTW_EXPORT(0x02ce3508, &PlayerSwimMove::enter_);
BOTW_EXPORT(0x02ce4a8c, &PlayerSwimMove::loadParams_);

BOTW_EXPORT(0x02ce4e64, &PlayerSwimMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce4fa4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ce4ff8, &PlayerSwimMove::isChangeable);
BOTW_EXPORT(0x02ce5000, &PlayerSwimMove::leave_);

} // namespace uking::action
