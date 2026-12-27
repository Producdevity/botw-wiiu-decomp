// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelChaseBattleMove.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isCurrentChildGuest(ksys::act::ai::Ai* self, u32 guest_str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

f32 invSqrtLynel(f32 x, f32 three, f32 half) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    const f32 half_est = est * half;
    return -std::fmaf(est_sq, x, -three) * half_est;
}

} // namespace

void LynelChaseBattleMove::loadParams_() {
    getStaticParam(&mSlowDownDist_s, "SlowDownDist");
    getStaticParam(&mSpeedUpDist_s, "SpeedUpDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
}

bool LynelChaseBattleMove::init_(sead::Heap* heap) { return true; }

void LynelChaseBattleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mField3c = 20.0f;
    mField40 = -1.0f;
    mField38 = 20.0f;
    const f32 result = botw::abi::call<f32>(0x0273f1d0u, this);
    if (botw::abi::call<bool>(0x0273f280u, this, result))
        botw::abi::call<void>(0x0273f2a4u, this);
    else
        botw::abi::call<void>(0x0273f354u, this);
}

void LynelChaseBattleMove::leave_() {}

void LynelChaseBattleMove::calc_() {
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFailed(child)) {
            setFailed();
            return;
        }
        if (!isCurrentChildGuest(this, 0x10121a10u))
            setFinished();
        else
            botw::abi::call<void>(0x0273f354u, this);
        return;
    }

    if (aiIsChildChangeable(child)) {
        const f32 dist = botw::abi::call<f32>(0x0273f1d0u, this);
        if (botw::abi::call<u32>(0x0273f77cu, this) != 0u) {
            setFailed();
            return;
        }
        if (isCurrentChildGuest(this, 0x10121a08u) &&
            botw::abi::call<bool>(0x0273f280u, this, dist)) {
            botw::abi::call<void>(0x0273f2a4u, this);
            return;
        }
    }

    child = vcallGetCurrentChild();
    auto* const actor = rawPtr(mActor);
    void* const target_pos = botw::abi::call<void*>(0x0294e940u, actor);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10121a1cu));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x0273ffc0u});
    child->setDynamicParamImpl<0x02740180u>(target_pos, key.ptr(), pmf.ptr());

    botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x34));
    if (static_cast<f32>(mField38) > detail::readGlobal<f32>(0x101219f0u))
        return;

    const u32 gear_mode = botw::abi::call<u32>(0x0273f47cu, this);
    void* const ctrl = detail::vcallAt<void*>(actor, 0xe8, 0x424);
    if (ctrl == nullptr)
        return;

    const void* const pos = botw::abi::call<const void*>(0x0294eb44u, actor);
    const f32 x = detail::readField<f32>(pos, 0x0);
    const f32 z = detail::readField<f32>(pos, 0x8);
    const f32 sq_len = std::fmaf(x, x, z * z);
    f32 inv_len = detail::readGlobal<f32>(0x101219b0u);
    if (sq_len > inv_len) {
        const f32 three = detail::readGlobal<f32>(0x101219b8u);
        const f32 half = detail::readGlobal<f32>(0x101219b4u);
        inv_len = invSqrtLynel(sq_len, three, half);
    }
    const f32 speed_val = (inv_len * sq_len) * detail::readGlobal<f32>(0x101219f4u);

    u32 cur_gear = detail::readField<u8>(ctrl, 0x0f);
    if (cur_gear == 0u)
        cur_gear = detail::readField<u8>(ctrl, 0x0d);

    const f32 max_gear_f = detail::readGlobal<f32>(0x101219f8u);
    if (gear_mode == 0u) {
        f32 up_f = static_cast<f32>(static_cast<s32>(cur_gear + 1u));
        if (up_f > max_gear_f)
            up_f = max_gear_f;
        detail::writeField<u32>(ctrl, 0xb8, 0u);
        detail::writeField<s32>(ctrl, 0xbc, detail::floatToS32(up_f));
        return;
    }

    if (gear_mode == 1u) {
        f32 up_f = static_cast<f32>(static_cast<s32>(cur_gear + 1u));
        if (up_f > max_gear_f)
            up_f = max_gear_f;
        const s32 up_gear = detail::floatToS32(up_f);

        f32 down_f = static_cast<f32>(static_cast<s32>(cur_gear) - 1);
        if (down_f < 2.0f)
            down_f = 2.0f;
        const s32 down_gear = detail::floatToS32(down_f);

        const f32 base_speed = detail::readField<f32>(ctrl, 0xec);
        const u32 table_ptr = detail::readField<u32>(ctrl, 0xf4);
        const s32 table_cnt = detail::readField<s32>(ctrl, 0xf8);
        const f32 default_scale = detail::readGlobal<f32>(0x1054d580u);

        auto getGearThresh = [table_ptr, table_cnt, base_speed, default_scale](s32 gear) -> f32 {
            if (gear == 0 || table_ptr == 0u)
                return default_scale * base_speed;
            const u32 row = (table_cnt > 1) ? 1u : 0u;
            const u32 entry_addr = table_ptr + row * 0x20u + static_cast<u32>(gear) * 8u - 4u;
            return detail::readGuest<f32>(entry_addr) * base_speed;
        };

        const f32 up_thresh = getGearThresh(up_gear);
        const f32 down_thresh = getGearThresh(down_gear);

        if (!(speed_val < up_thresh)) {
            detail::writeField<u32>(ctrl, 0xb8, 0u);
            detail::writeField<s32>(ctrl, 0xbc, up_gear);
            return;
        }
        if (!(speed_val > down_thresh)) {
            detail::writeField<u32>(ctrl, 0xb8, 0u);
            detail::writeField<s32>(ctrl, 0xbc, down_gear);
            return;
        }
    } else if (gear_mode == 2u) {
        f32 down_f = static_cast<f32>(static_cast<s32>(cur_gear) - 1);
        if (down_f < 2.0f)
            down_f = 2.0f;
        detail::writeField<u32>(ctrl, 0xb8, 0u);
        detail::writeField<s32>(ctrl, 0xbc, detail::floatToS32(down_f));
        return;
    }

    detail::writeField<u32>(ctrl, 0xb8, 0u);
    detail::writeField<u32>(ctrl, 0xbc, cur_gear);
}

bool LynelChaseBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cac8u, 0x1048cac4u, 0x10121990u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121980u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121970u>>(type);
}

BOTW_EXPORT(0x0273fe98, &LynelChaseBattleMove::loadParams_);

BOTW_EXPORT(0x0273f174, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0273f1c8, &LynelChaseBattleMove::init_);
BOTW_EXPORT(0x0273f404, &LynelChaseBattleMove::enter_);
BOTW_EXPORT(0x0273f7a0, &LynelChaseBattleMove::calc_);
BOTW_EXPORT(0x0273fe94, &LynelChaseBattleMove::leave_);
BOTW_EXPORT(0x02740314, &LynelChaseBattleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
