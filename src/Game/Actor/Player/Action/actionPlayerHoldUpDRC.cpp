// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHoldUpDRC.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
constexpr u32 kApproxTanScalarAddr = 0x04210340u;

struct HoldUpDRCPlayerView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x08);
    be<u32> mFlags8e8{};
    BOTW_PAD(0x8ec, 0x12b8 - 0x8ec);
    be<f32> mTimer{};
};
BOTW_CHECK_OFFSET(HoldUpDRCPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(HoldUpDRCPlayerView, mFlags8e8, 0x8e8);
BOTW_CHECK_OFFSET(HoldUpDRCPlayerView, mTimer, 0x12b8);

bool checkHoldUpAsEvent(void* actor, u32 event_id, u32 key_addr, u32 use_upper) {
    botw::GuestLocal<sead::SafeString> key;
    detail::writeField<u32>(key.ptr(), 0x0, detail::readGlobal<u32>(key_addr));
    detail::writeField<u32>(key.ptr(), 0x4, detail::readGlobal<u32>(key_addr + 4u));
    void* as_ctrl = detail::readPtr(actor, 0x394);
    return botw::abi::call<s32>(0x0370f324u, as_ctrl, event_id, 0u, use_upper, use_upper, key.ptr(),
                                1u) != 0;
}

f32 invSqrtHoldUp(f32 x, f32 half, f32 three) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    const f32 half_est = est * half;
    return -std::fmaf(est_sq, x, -three) * half_est;
}

} // namespace

void PlayerHoldUpDRC::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<HoldUpDRCPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 1u;
    player->mFlags8e8 = static_cast<u32>(player->mFlags8e8) | 2u;
    const u32 cond = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
    detail::vcallAt<void>(&mASName_d, 0x04, 0x1c);
    const f32 blend = detail::readGlobal<f32>(0x101d0df0u);
    if (cond != 0)
        botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor), mASName_d.cstr(), 0u, blend);
    else
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), mASName_d.cstr(), 1u, blend);
    player = reinterpret_cast<HoldUpDRCPlayerView*>(detail::ptrOf(mActor));
    player->mTimer = detail::readGlobal<f32>(0x101d0df4u);
}

void PlayerHoldUpDRC::calc_() {
    void* actor = detail::ptrOf(mActor);
    u32 dir_x_bits = detail::readField<u32>(actor, 0x1570);
    const f32 dir_y_in = detail::readField<f32>(actor, 0x1580);
    u32 dir_z_bits = detail::readField<u32>(actor, 0x1590);

    const f32 dir_x_in = std::bit_cast<f32>(dir_x_bits);
    const f32 dir_z_in = std::bit_cast<f32>(dir_z_bits);
    f32 dir_y = dir_y_in;

    const f32 xy_sq = std::fmaf(dir_x_in, dir_x_in, dir_y_in * dir_y_in);
    const f32 sq_len = std::fmaf(dir_z_in, dir_z_in, xy_sq);
    const f32 default_angle = detail::readGlobal<f32>(0x101d0df4u);

    if (sq_len > default_angle) {
        const f32 inv_len = invSqrtHoldUp(sq_len, detail::readGlobal<f32>(0x101d0dfcu),
                                          detail::readGlobal<f32>(0x101d0e00u));
        actor = detail::ptrOf(mActor);
        dir_x_bits = std::bit_cast<u32>(dir_x_in * inv_len);
        dir_y = dir_y_in * inv_len;
        dir_z_bits = std::bit_cast<u32>(dir_z_in * inv_len);
    }

    f32 target_angle = default_angle;
    if ((detail::readField<u32>(actor, 0x840) & 0x8000u) != 0u &&
        (detail::readField<u32>(actor, 0x840) & 0x10000u) == 0u) {
        target_angle = detail::readField<f32>(actor, 0x19e4);
    }

    const f64 tan_val =
        botw::abi::call<f64>(kApproxTanScalarAddr,
                             static_cast<f64>(target_angle * detail::readGlobal<f32>(0x101d0e0cu)));

    void* timer_mgr = detail::readGlobalPtr(0x1047c258u);
    void* timer_field = detail::fieldPtr(detail::ptrOf(mActor), 0x12b8);
    const u32 core_id = botw::abi::call<u32>(kOSGetCoreIdAddr);
    const u32 slot_idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 slot_off = slot_idx < 3u ? static_cast<s32>(0xc0u + slot_idx * 4u) : 0xc0;
    void* dt_ptr = detail::readPtr(timer_mgr, slot_off);
    const f32 step = detail::readGlobal<f32>(0x101d0e10u) * detail::readField<f32>(dt_ptr, 0);
    botw::abi::call<void>(0x02034490u, timer_field, tan_val, step);

    actor = detail::ptrOf(mActor);
    const f32 timer_val = detail::readField<f32>(actor, 0x12b8);
    detail::writeField<u32>(actor, 0x1bd0, dir_x_bits);
    detail::writeField<u32>(actor, 0x1bd8, dir_z_bits);
    detail::writeField<f32>(actor, 0x1bd4, dir_y - timer_val);

    const u32 mode = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
    const u32 use_upper = mode != 0u ? 1u : 0u;

    if (checkHoldUpAsEvent(detail::ptrOf(mActor), 0x53u, 0x101d0d90u, use_upper) ||
        checkHoldUpAsEvent(detail::ptrOf(mActor), 0x4du, 0x101d0d90u, use_upper)) {
        void* flags_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(flags_actor, 0x840,
                                detail::readField<u32>(flags_actor, 0x840) | 0x8000u);
    }

    if (checkHoldUpAsEvent(detail::ptrOf(mActor), 0x54u, 0x101d0d90u, use_upper) ||
        checkHoldUpAsEvent(detail::ptrOf(mActor), 0x4fu, 0x101d0d90u, use_upper)) {
        void* flags_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(flags_actor, 0x840,
                                detail::readField<u32>(flags_actor, 0x840) & ~0x8000u);
    }

    if (checkHoldUpAsEvent(detail::ptrOf(mActor), 0x46u, 0x101d0d90u, use_upper) ||
        checkHoldUpAsEvent(detail::ptrOf(mActor), 0x4eu, 0x101d0d90u, use_upper)) {
        void* flags_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(flags_actor, 0x840,
                                detail::readField<u32>(flags_actor, 0x840) | 0x10000u);
    }

    if (checkHoldUpAsEvent(detail::ptrOf(mActor), 0x45u, 0x101d0d90u, use_upper) ||
        checkHoldUpAsEvent(detail::ptrOf(mActor), 0x4cu, 0x101d0d90u, use_upper)) {
        void* flags_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(flags_actor, 0x840,
                                detail::readField<u32>(flags_actor, 0x840) & ~0x10000u);
    }

    if (botw::abi::call<s32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), use_upper,
                             use_upper) != 0 ||
        checkHoldUpAsEvent(detail::ptrOf(mActor), 2u, 0x101d0d98u, use_upper)) {
        setFinished();
    }

    if (mode == 0u) {
        void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
        void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (as_ctrl != nullptr && sub != nullptr)
            botw::abi::call<void>(0x02c99a48u, this, as_ctrl, sub);
    }

    mASName_d.callAssureTermination();
    botw::GuestLocal<sead::SafeString> expected(mASName_d.cstr());
    const auto* current_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), use_upper, use_upper);
    if (!current_as->isEqual(*expected))
        setFinished();
}

void PlayerHoldUpDRC::loadParams_() {
    getDynamicParam(&mIsContinued_d, "IsContinued");
    getDynamicParam(&mASName_d, "ASName");
}

void PlayerHoldUpDRC::leave_() {}

bool PlayerHoldUpDRC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff4cu, 0x10490fecu, 0x101d0de0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0da0u>>(type);
}

bool PlayerHoldUpDRC::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9997c, &PlayerHoldUpDRC::enter_);
BOTW_EXPORT(0x02c99ff8, &PlayerHoldUpDRC::calc_);
BOTW_EXPORT(0x02c9a898, &PlayerHoldUpDRC::loadParams_);

BOTW_EXPORT(0x02c9a894, &PlayerHoldUpDRC::leave_);
BOTW_EXPORT(0x02c9b16c, &PlayerHoldUpDRC::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9b2ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9b300, &PlayerHoldUpDRC::isChangeable);

} // namespace uking::action
