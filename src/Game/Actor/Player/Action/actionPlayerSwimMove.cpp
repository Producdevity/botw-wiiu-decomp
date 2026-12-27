// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimMove.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

bool isSafeStringEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    lhs->callAssureTermination();
    lhs->callAssureTermination();
    const char* const lhs_str = detail::ptrOf(lhs->mStringTop);
    rhs->callAssureTermination();
    const char* const rhs_str = detail::ptrOf(rhs->mStringTop);
    if (lhs_str == rhs_str) {
        return true;
    }
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ch_a = static_cast<u8>(lhs_str[i]);
        const u8 ch_b = static_cast<u8>(rhs_str[i]);
        if (ch_a != ch_b) {
            return false;
        }
        if (ch_a == nul) {
            return true;
        }
    }
    return false;
}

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

void PlayerSwimMove::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x037966a8u, actor) == 0u) {
        return;
    }

    botw::abi::call<void>(0x02d52ea0u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02ce3604u, this);

    actor = detail::ptrOf(mActor);
    const void* const equip_mgr = detail::readPtr(actor, 0x1298);
    const f32 move_x = detail::readField<f32>(equip_mgr, 0x11c);
    const f32 move_y = detail::readField<f32>(equip_mgr, 0x120);
    const f32 len_sq = std::fmaf(
        move_x, move_x, static_cast<f32>(static_cast<f64>(move_y) * static_cast<f64>(move_y)));
    const f32 zero = detail::readGlobal<f32>(0x101da970u);

    f32 move_speed = 0.0f;
    if (len_sq > zero) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(len_sq));
        const f32 sq = static_cast<f32>(est * est);
        const f32 half_est =
            static_cast<f32>(est * static_cast<f64>(detail::readGlobal<f32>(0x101da980u)));
        const f32 nr = -std::fmaf(sq, len_sq, -detail::readGlobal<f32>(0x101da984u));
        const f32 inv_sqrt = nr * half_est;
        move_speed = inv_sqrt * len_sq;
    } else {
        move_speed = zero * len_sq;
    }

    botw::abi::call<void>(0x037130a8u, detail::readPtr(actor, 0x394), 0u, 1u, 0u, move_speed);

    void* const player = detail::ptrOf(mActor);
    bool use_zora = false;
    if (botw::abi::call<u32>(0x02de4280u, detail::readPtr(player, 0x1298), 13u) != 0u) {
        if (detail::vcallAt<u32>(player, 0xe8, 0x654) == 0u &&
            (detail::readField<u32>(player, 0x840) & 0x2000u) == 0u &&
            detail::vcallAt<u32>(player, 0xe8, 0x594) == 0u) {
            use_zora = true;
        }
    }

    if (use_zora) {
        void* const as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
        botw::GuestLocal<be<u32>> anim_state;
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), anim_state.ptr());
        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        const u32 diff = (detail::readField<u32>(detail::ptrOf(mActor), 0x1694) -
                          static_cast<u32>(*anim_state)) &
                         mask;
        botw::GuestLocal<be<u32>> diff_local;
        *diff_local = diff;
        const u32 abs_diff = botw::abi::call<u32>(0x037cd5acu, diff_local.ptr());
        const u64 biased_bits = (0x43300000ull << 32) | static_cast<u64>(abs_diff ^ 0x80000000u);
        const f32 angle_float = static_cast<f32>(std::bit_cast<f64>(biased_bits) -
                                                 detail::readGlobal<f64>(0x101da9b0u));
        const f32 as_param = angle_float * detail::readGlobal<f32>(0x1058039cu);
        botw::abi::call<void>(0x03713060u, as_list, 9u, 0u, as_param);

        botw::GuestLocal<sead::SafeString> target_as(sead::SafeString::fromGuestAddr(0x101da9c0u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        if (!isSafeStringEqual(cur_as, target_as.ptr())) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101da9c0u), 1u,
                                  detail::readGlobal<f32>(0x101da9bcu));
        }
    } else {
        void* const cur_actor = detail::ptrOf(mActor);
        if ((detail::readField<u32>(cur_actor, 0x83c) & 0x2u) != 0u) {
            const f32 speed_scaled = move_speed * detail::readGlobal<f32>(0x101da9b8u);
            botw::abi::call<void>(0x037130a8u, detail::readPtr(cur_actor, 0x394), 0u, 0u, 0u,
                                  speed_scaled);
        }
        botw::GuestLocal<sead::SafeString> target_as(sead::SafeString::fromGuestAddr(0x101da9ccu));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        if (!isSafeStringEqual(cur_as, target_as.ptr())) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101da9ccu), 1u,
                                  detail::readGlobal<f32>(0x101da9bcu));
        }
    }

    actor = detail::ptrOf(mActor);
    if (!(detail::readField<f32>(actor, 0x1ac4) > detail::readGlobal<f32>(0x101da97cu)) &&
        detail::readField<f32>(actor, 0x1ae4) == zero) {
        detail::setFinished(this);
        actor = detail::ptrOf(mActor);
    }

    f32 energy = (detail::readField<u32>(actor, 0x83c) & 0x2u) != 0u
                     ? static_cast<f32>(*mEnergyDash_s)
                     : static_cast<f32>(*mEnergyMove_s);
    if ((detail::readField<u32>(actor, 0x840) & 0x20u) != 0u) {
        const void* const sub39c = detail::readPtr(actor, 0x39c);
        const void* const sub78 = detail::readPtr(sub39c, 0x78);
        const u32 count = detail::readField<u32>(sub78, 0x240);
        const void* elem_ptr = detail::readPtr(sub78, 0x244);
        if (count > 21u) {
            elem_ptr = detail::fieldPtr(elem_ptr, 21 * 4);
        }
        const void* const rate_obj = detail::readPtr(elem_ptr, 0);
        energy = energy * detail::readField<f32>(rate_obj, 0x94c);
    }

    botw::abi::call<void>(0x02d90a54u, actor, 0u, energy);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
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
BOTW_EXPORT(0x02ce4618, &PlayerSwimMove::calc_);
BOTW_EXPORT(0x02ce4a8c, &PlayerSwimMove::loadParams_);

BOTW_EXPORT(0x02ce4e64, &PlayerSwimMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce4fa4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ce4ff8, &PlayerSwimMove::isChangeable);
BOTW_EXPORT(0x02ce5000, &PlayerSwimMove::leave_);

} // namespace uking::action
