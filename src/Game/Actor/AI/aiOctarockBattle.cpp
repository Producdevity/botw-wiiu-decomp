// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOctarockBattle.h"

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void enter_ShootingEnemyBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);
void helper_ai_02596b9c(void* self);
void helper_ai_025966b8(void* self, u32 param_b);

void OctarockBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    enter_ShootingEnemyBattle(this, params);
    mBaseTimer = mSavedTimer;
    if (*mIsFirstAttackIntervalZero_s == 0u)
        return;
    if (botw::abi::call<u32>(0x030e9a80u, this, 0u) != 0u)
        return;
    if (botw::abi::call<u32>(0x030e9a80u, this, 4u) != 0u)
        return;
    helper_ai_025966b8(this, 0u);
}

void OctarockBattle::calc_() {
    ActionBase* child = vcallGetCurrentChild();

    bool in_hide_mode = true;
    botw::GuestLocal<sead::SafeString> hide_key_a(sead::SafeString::fromGuestAddr(0x10133ca0u));
    if (botw::abi::call<u32>(0x037b82e8u, this, hide_key_a.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> hide_key_b(sead::SafeString::fromGuestAddr(0x10133c6cu));
        if (botw::abi::call<u32>(0x037b82e8u, this, hide_key_b.ptr()) == 0u)
            in_hide_mode = false;
    }

    void* linked_pos = nullptr;
    if (!in_hide_mode) {
        botw::abi::call<void>(0x0289d474u, this);
        linked_pos = botw::abi::call<void*>(0x0294eb44u, detail::ptrOf(mActor));
    } else {
        if (mFlag60 == 0u && detail::vcallAt<u32>(this, 0xc, 0x164) == 0u)
            mFlag60 = 1u;

        if (detail::vcallAt<u32>(child, 0xc, 0x2c) == 0u &&
            detail::vcallAt<u32>(child, 0xc, 0x24) == 0u) {
            const u8 flag_snapshot = mFlag60;
            auto* partner_pos =
                botw::abi::call<sead::Vector3f*>(0x0294e9e0u, detail::ptrOf(mActor));
            botw::GuestLocal<sead::SafeString> target_key(
                sead::SafeString::fromGuestAddr(0x10133c88u));
            botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x027d8388u});
            if (flag_snapshot != 0u) {
                child->setDynamicParamImpl<0x027d8548u>(partner_pos, target_key.ptr(), pmf.ptr());
            } else {
                botw::GuestLocal<sead::Vector3f> offset_pos{};
                offset_pos->x =
                    static_cast<f32>(partner_pos->x) + static_cast<f32>(mTargetOffset.x);
                offset_pos->y =
                    static_cast<f32>(partner_pos->y) + static_cast<f32>(mTargetOffset.y);
                offset_pos->z =
                    static_cast<f32>(partner_pos->z) + static_cast<f32>(mTargetOffset.z);
                child->setDynamicParamImpl<0x027d8548u>(offset_pos.ptr(), target_key.ptr(),
                                                        pmf.ptr());
            }
            linked_pos = botw::abi::call<void*>(0x0294eb44u, detail::ptrOf(mActor));
        } else {
            if (detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
                setFailed();
            } else {
                helper_ai_02596b9c(this);
                detail::vcallAt<void>(this, 0xc, 0x12c);
            }
            linked_pos = botw::abi::call<void*>(0x0294eb44u, detail::ptrOf(mActor));
        }
    }

    botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x10133c94u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pos_pmf(ksys::act::ai::GhsPmf{0, -1, 0x027d8388u});
    child->setDynamicParamImpl<0x027d8548u>(linked_pos, pos_key.ptr(), pos_pmf.ptr());
}

void OctarockBattle::leave_() {
    mSavedTimer = mBaseTimer;
    botw::abi::call<void>(0x0289d7e8u, this);
}

void OctarockBattle::loadParams_() {
    botw::abi::call<void>(0x0289d7ecu, this); // uking::ai::ShootingEnemyBattle::loadParams_
    getStaticParam(&mActorDisplayRadius_s, "ActorDisplayRadius");
    getStaticParam(&mAttackDistMin_s, "AttackDistMin");
    getStaticParam(&mIsAttackOnlyOutScreen_s, "IsAttackOnlyOutScreen");
    getStaticParam(&mIsHideMode_s, "IsHideMode");
    getStaticParam(reinterpret_cast<gptr<const be<bool>>*>(&mIsFirstAttackIntervalZero_s),
                   "IsFirstAttackIntervalZero");
    getStaticParam(&mIsLostAttack_s, "IsLostAttack");
    getStaticParam(&mShootActorKey_s, "ShootActorKey");
    getStaticParam(&mVacuumPartsKey_s, "VacuumPartsKey");
}

bool OctarockBattle::init_(sead::Heap* heap) {
    constexpr u32 kShootingEnemyBattleInit = 0x0289d434u;
    if (botw::abi::call<u32>(kShootingEnemyBattleInit, this, heap) == 0u)
        return false;
    mSavedTimer = 0;
    return true;
}

BOTW_EXPORT(0x027d740c, &OctarockBattle::enter_);
BOTW_EXPORT(0x027d7484, &OctarockBattle::calc_);
BOTW_EXPORT(0x027d7928, &OctarockBattle::leave_);
BOTW_EXPORT(0x027d7934, &OctarockBattle::loadParams_);

BOTW_EXPORT(0x027d7360, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0289d3e0u>);
BOTW_EXPORT(0x027d8694, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d73b4, &OctarockBattle::init_);

} // namespace uking::ai
