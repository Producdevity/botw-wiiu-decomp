// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaboShootingStarBrightTower.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct TowerFlagsAt90View {
    BOTW_PAD(0x00, 0x90);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(TowerFlagsAt90View, mFlags, 0x90);

struct TowerFlagsAt10View {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(TowerFlagsAt10View, mFlags, 0x10);

struct TowerActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mEffectCtrl{};
    BOTW_PAD(0xf8, 0x26c);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x30);
    gptr<TowerFlagsAt90View> mSub398{};
    BOTW_PAD(0x39c, 0x14);
    gptr<TowerFlagsAt10View> mSub3b0{};
};
BOTW_CHECK_OFFSET(TowerActorView, mEffectCtrl, 0xf4);
BOTW_CHECK_OFFSET(TowerActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(TowerActorView, mSub398, 0x398);
BOTW_CHECK_OFFSET(TowerActorView, mSub3b0, 0x3b0);

struct TowerObjView {
    BOTW_PAD(0x00, 0x34);
    be<u32> mPosX{};
    be<u32> mPosY{};
    be<u32> mPosZ{};
};
BOTW_CHECK_OFFSET(TowerObjView, mPosX, 0x34);

struct TowerRawVec3 {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(TowerRawVec3, 0x0c);

} // namespace

void CollaboShootingStarBrightTower::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* tower = botw::abi::call<TowerObjView*>(0x03638aacu, &mTowerHash);
    if (!tower)
        return;
    botw::abi::call<void>(0x036397a0u, tower);
    botw::abi::call<void>(0x0363981cu, tower);
    auto* actor = reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor));
    actor->mFlags364 = static_cast<u32>(actor->mFlags364) | 0x20u;
    auto* actor2 = reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor));
    auto* sub = detail::ptrOf(actor2->mSub398);
    sub->mFlags = static_cast<u32>(sub->mFlags) & ~0x80000u;
    botw::GuestLocal<TowerRawVec3> pos;
    pos->x = tower->mPosX;
    pos->y = tower->mPosY;
    pos->z = tower->mPosZ;
    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), detail::globalPtr(0x1002ce00u), 2u,
                          mEffectHandle);
    botw::abi::call<void>(0x0383f3d8u, mEffectHandle, pos.ptr());
    botw::GuestLocal<be<s32>> effectType;
    *effectType = 19;
    auto* ctrl =
        detail::ptrOf(reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor))->mEffectCtrl);
    botw::abi::call<void>(0x03487360u, ctrl, effectType.ptr());
    constexpr f32 kEpsilon = 0x1.0p-23f;
    botw::abi::call<void>(
        0x03489868u,
        detail::ptrOf(reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor))->mEffectCtrl),
        detail::globalPtr(0x10549dd0u), kEpsilon);
    botw::abi::call<void>(
        0x03489708u,
        detail::ptrOf(reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor))->mEffectCtrl),
        detail::globalPtr(0x10549dd0u), kEpsilon);
    botw::abi::call<void>(
        0x0348cfa4u,
        detail::ptrOf(reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor))->mEffectCtrl), 0.0f);
    botw::abi::call<void>(
        0x03486d80u,
        detail::ptrOf(reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor))->mEffectCtrl),
        pos.ptr(), 1u);
    auto* actor3 = reinterpret_cast<TowerActorView*>(detail::ptrOf(mActor));
    auto* sub3 = detail::ptrOf(actor3->mSub3b0);
    sub3->mFlags = static_cast<u32>(sub3->mFlags) | 0x40u;
}

bool CollaboShootingStarBrightTower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ce8u, 0x10487cecu, 0x1002cde8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cdd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cdc8u>>(type);
}

void CollaboShootingStarBrightTower::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x03638aacu, detail::fieldPtr(this, 0x24));
    if (res_3 == 0) {
        u32 res_4 = botw::abi::call<u32>(0x02147404u, this);
        if (res_4 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        u32 res_5 = botw::abi::call<u32>(0x036397a0u, res_3);
        if (res_5 != 0) {
            u32 res_6 = botw::abi::call<u32>(0x02147404u, this);
            if (res_6 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            detail::setFailed(this);
            u32 res_7 = botw::abi::call<u32>(0x02147404u, this);
            if (res_7 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        }
    }
}

void CollaboShootingStarBrightTower::loadParams_() {
    getAITreeVariable(&mCollaboShootingStarId_a, "CollaboShootingStarId");
    auto* star_id = detail::ptrOf(mCollaboShootingStarId_a);
    detail::vcallAt<void>(star_id, 0x04, 0x1c);
    botw::GuestLocal<sead::SafeString> tmp(star_id->cstr());
    botw::abi::call<void>(0x030b0cb8u, &mTowerName, tmp.ptr());
    detail::vcallAt<void>(tmp.ptr(), 0x04, 0x1c);
    mTowerHash = botw::abi::call<u32>(0x030c5d30u, tmp->cstr());
}

BOTW_EXPORT(0x021472a4, &CollaboShootingStarBrightTower::enter_);
BOTW_EXPORT(0x021474ac, &CollaboShootingStarBrightTower::calc_);
BOTW_EXPORT(0x0214754c, &CollaboShootingStarBrightTower::loadParams_);
BOTW_EXPORT(0x02147248, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021476ec, &CollaboShootingStarBrightTower::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
