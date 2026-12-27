// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSitStart.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include <array>
#include <cmath>

namespace uking::action {

namespace {

u32 lookupSitAtanIdx(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 computeSitYaw(f32 dx, f32 dz, f32 zero) {
    if (dz == zero && dx == zero) {
        return 0u;
    }
    if (!(dz < zero)) {
        if (!(dx < zero)) {
            if (!(dz < dx)) {
                return lookupSitAtanIdx(dx / dz);
            }
            return 0x40000000u - lookupSitAtanIdx(dz / dx);
        }
        if (!(dz < -dx)) {
            return static_cast<u32>(-static_cast<s32>(lookupSitAtanIdx(-(dx / dz))));
        }
        return 0xc0000000u + lookupSitAtanIdx(-(dz / dx));
    }
    if (!(dx < zero)) {
        if (!(-dz < dx)) {
            return 0x80000000u - lookupSitAtanIdx(-(dx / dz));
        }
        return 0x40000000u + lookupSitAtanIdx(-(dz / dx));
    }
    if (!(dz > dx)) {
        return 0x80000000u + lookupSitAtanIdx(dx / dz);
    }
    return 0xc0000000u - lookupSitAtanIdx(dz / dx);
}

} // namespace

bool PlayerSitStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490010u, 0x104910b0u, 0x101d8084u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8044u>>(type);
}

void PlayerSitStart::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d80a8u), 1u,
                          detail::readGlobal<f32>(0x101d8094u));
    void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (comp == nullptr) {
        return;
    }
    const f32 zero = detail::readGlobal<f32>(0x101d8098u);
    botw::abi::call<void>(0x0344a37cu, comp, zero);

    botw::GuestLocal<std::array<u8, 0x0cu>> actor_ref{};
    if (botw::abi::call<u32>(0x03172cc0u, detail::readGlobalPtr(0x1046ce48u), actor_ref.ptr()) !=
        0u) {
        const void* mtx_ptr = botw::abi::call<const void*>(0x030e3a9cu, actor_ref.ptr());
        std::array<f32, 12> mtx{};
        for (u32 i = 0; i < 12u; ++i) {
            mtx[i] = detail::readField<f32>(mtx_ptr, static_cast<s32>(i * 4u));
        }

        f32 dir_x = mtx[2];
        f32 dir_y = mtx[6];
        f32 dir_z = mtx[10];
        const f32 pos_x = mtx[3];
        const f32 pos_y = mtx[7];
        const f32 pos_z = mtx[11];

        const f32 sq_len = std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));
        if (sq_len > zero) {
            const f32 inv_len = detail::invSqrt(sq_len);
            dir_x = dir_x * inv_len;
            dir_y = dir_y * inv_len;
            dir_z = dir_z * inv_len;
        }

        const f32 xy_scale = detail::readGlobal<f32>(0x101d80a4u);
        botw::GuestLocal<sead::Vector3f> target_pos{};
        target_pos->x = pos_x + (dir_x * xy_scale);
        target_pos->y = pos_y + (dir_y * xy_scale);
        target_pos->z = pos_z + dir_z;
        botw::abi::call<void>(0x0344b8e4u, comp, target_pos.ptr());

        const u32 yaw = computeSitYaw(-dir_x, -dir_z, zero);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, yaw);

        const u32 target_yaw = detail::readField<u32>(detail::ptrOf(mActor), 0x1694);
        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        const u32 opp_yaw = (target_yaw + 0x80000000u) & mask;
        botw::GuestLocal<be<u32>> cur_yaw{};
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_yaw.ptr());
        botw::GuestLocal<be<u32>> diff_yaw{(opp_yaw - static_cast<u32>(*cur_yaw)) & mask};
        botw::abi::call<void>(0x02d6852cu, detail::ptrOf(mActor), diff_yaw.ptr());
    }
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

void PlayerSitStart::calc_() {
    botw::abi::call<void>(0x02d7af44u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u));
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x0370e3bcu, val_1, 0x0u, 0x0u);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

void PlayerSitStart::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a37cu, res_1, 1.0f);
}

BOTW_EXPORT(0x02cd2d4c, &PlayerSitStart::enter_);
BOTW_EXPORT(0x02cd3240, &PlayerSitStart::calc_);
BOTW_EXPORT(0x02cd329c, &PlayerSitStart::leave_);
BOTW_EXPORT(0x02cd359c, &PlayerSitStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd36dc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd2ce8, &constructActionWithPad<PlayerSitStart, 0x101d80bcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
