// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonChangeState.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix33Raw {
    be<f32> m[9];
};

struct Matrix34Raw {
    be<f32> m[12];
};

struct EventStringParam {
    be<u32> cstr;
    be<u32> vtbl;
    be<f32> value;
};

[[maybe_unused]] f32 getDeltaTime() {
    void* mgr = detail::readGlobalPtr(0x1047c258u);
    u32 idx = botw::abi::call<u32>(0x020077c4u);
    u32 slot = detail::readGlobal<u32>(0x1054aba0u + idx * 4u);
    u32 offset = 0xc0u + (slot < 3u ? slot * 4u : 0u);
    void* dt_ptr = detail::readPtr(mgr, static_cast<s32>(offset));
    return detail::readField<f32>(dt_ptr, 0);
}

[[maybe_unused]] void normalizeVec(sead::Vector3f& v) {
    f32 x = static_cast<f32>(v.x);
    f32 y = static_cast<f32>(v.y);
    f32 z = static_cast<f32>(v.z);
    f32 sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq > 0.0f) {
        f32 inv = 1.0f / std::sqrt(sq);
        v.x = x * inv;
        v.y = y * inv;
        v.z = z * inv;
    }
}

[[maybe_unused]] void normalizeFieldVec(void* base, s32 offset) {
    f32 x = detail::readField<f32>(base, offset);
    f32 y = detail::readField<f32>(base, offset + 4);
    f32 z = detail::readField<f32>(base, offset + 8);
    f32 sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq > 0.0f) {
        f32 inv = 1.0f / std::sqrt(sq);
        detail::writeField<f32>(base, offset, x * inv);
        detail::writeField<f32>(base, offset + 4, y * inv);
        detail::writeField<f32>(base, offset + 8, z * inv);
    }
}

} // namespace

void GanonChangeState::calc_() {
    void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x28), detail::ptrOf(mActor));

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    botw::GuestLocal<sead::Vector3f> pos_copy;
    f32 ax = detail::readField<f32>(actor, 0x204);
    f32 ay = detail::readField<f32>(actor, 0x214);
    f32 az = detail::readField<f32>(actor, 0x224);
    pos->x = ax;
    pos->y = ay;
    pos->z = az;
    pos_copy->x = ax;
    pos_copy->y = ay;
    pos_copy->z = az;

    botw::GuestLocal<EventStringParam> ev_param;
    ev_param->cstr = 0x10263a00u;
    ev_param->vtbl = 0x10263910u;
    ev_param->value = 0.0f;

    if (botw::abi::call<bool>(0x029534d8u, actor, 47u, ev_param.ptr(), 0u, 0u)) {
        const u8* str_ptr = detail::readPtr<const u8>(ev_param.ptr(), 0);
        f32 height_offset = 8.0f;
        if (*str_ptr != detail::readGlobal<u8>(0x10263a00u))
            height_offset = botw::abi::call<f32>(0x030b3e30u, ev_param.ptr());

        botw::GuestLocal<sead::Vector3f> cur_target;
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), cur_target.ptr());
        pos->x = static_cast<f32>(cur_target->x);
        pos->y = static_cast<f32>(cur_target->y);
        pos->z = static_cast<f32>(cur_target->z);

        f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), detail::fieldPtr(this, 0x1c));
        f32 diff_dist = dist - detail::readField<f32>(this, 0x18);

        f32 dt1 = getDeltaTime();
        botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x18), 3.0f,
                              0.10999999940395355f * dt1);

        f32 target_y = detail::readField<f32>(this, 0x20) + height_offset;
        f32 duration = static_cast<f32>(ev_param->value);
        f32 dy = target_y - static_cast<f32>(pos_copy->y);
        dy = (dy >= 0.0f) ? dy : 0.0f;
        if (duration > 0.0f)
            dy /= duration;

        f32 dt2 = getDeltaTime();
        botw::abi::call<void>(0x02034490u, &pos_copy->y, target_y, dy * dt2);

        f32 vx = static_cast<f32>(pos_copy->x) - static_cast<f32>(pos->x);
        f32 vy = static_cast<f32>(pos_copy->y) - static_cast<f32>(pos->y);
        f32 vz = static_cast<f32>(pos_copy->z) - static_cast<f32>(pos->z);
        f32 sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
        if (sq > 0.0f) {
            f32 inv = 1.0f / std::sqrt(sq);
            vx = (vx * inv) * diff_dist;
            vy = (vy * inv) * diff_dist;
            vz = (vz * inv) * diff_dist;
        } else {
            vx *= diff_dist;
            vy *= diff_dist;
            vz *= diff_dist;
        }

        pos->x = static_cast<f32>(pos->x) + vx;
        pos->y = static_cast<f32>(pos->y) + vy;
        pos->z = static_cast<f32>(pos->z) + vz;

        botw::GuestLocal<be<u32>> mode;
        *mode = 3u;
        botw::abi::call<void>(0x0344a898u, ctrl, mode.ptr());
    }

    if (botw::abi::call<bool>(0x029534d8u, detail::ptrOf(mActor), 41u, 0u, 0u, 0u)) {
        botw::GuestLocal<sead::Vector3f> cur_target;
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), cur_target.ptr());

        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = static_cast<f32>(cur_target->x) - static_cast<f32>(pos_copy->x);
        dir->y = static_cast<f32>(cur_target->y) - static_cast<f32>(pos_copy->y);
        dir->z = static_cast<f32>(cur_target->z) - static_cast<f32>(pos_copy->z);

        botw::GuestLocal<sead::Vector3f> normal;
        *normal = *pos_copy;
        botw::abi::call<void>(0x024769e4u, normal.ptr(), detail::ptrOf(mActor), 10.0f);

        f32 dt3 = getDeltaTime();
        botw::abi::call<void>(0x020077e4u, detail::fieldPtr(this, 0x4c), normal.ptr(),
                              0.029999999329447746f * dt3);
        normalizeFieldVec(this, 0x4c);

        botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), detail::fieldPtr(this, 0x4c));
        normalizeVec(*dir);

        botw::GuestLocal<Matrix33Raw> rot33;
        botw::abi::call<void>(0x037cffacu, rot33.ptr(), dir.ptr(), detail::fieldPtr(this, 0x4c),
                              0u);
        for (int i = 0; i < 9; ++i)
            detail::writeField<f32>(this, 0x28 + i * 4, static_cast<f32>(rot33->m[i]));

        botw::abi::call<void>(0x0344a2d0u, ctrl, detail::fieldPtr(this, 0x4c));

        botw::GuestLocal<sead::Vector3f> up_scaled;
        up_scaled->x = detail::readField<f32>(this, 0x4c) * 29.0f;
        up_scaled->y = detail::readField<f32>(this, 0x50) * 29.0f;
        up_scaled->z = detail::readField<f32>(this, 0x54) * 29.0f;
        botw::abi::call<void>(0x0344a2fcu, ctrl, up_scaled.ptr());
    } else {
        botw::GuestLocal<sead::Vector3f> cur_target;
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), cur_target.ptr());

        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = static_cast<f32>(cur_target->x) - static_cast<f32>(pos_copy->x);
        dir->y = static_cast<f32>(cur_target->y) - static_cast<f32>(pos_copy->y);
        dir->z = static_cast<f32>(cur_target->z) - static_cast<f32>(pos_copy->z);

        botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), detail::fieldPtr(this, 0x4c));
        normalizeVec(*dir);

        botw::GuestLocal<Matrix33Raw> rot33;
        botw::abi::call<void>(0x037cffacu, rot33.ptr(), dir.ptr(), detail::fieldPtr(this, 0x4c),
                              0u);
        botw::abi::call<void>(0x02b7fcf4u, detail::fieldPtr(this, 0x28), rot33.ptr(),
                              0.07999999821186066f, 0.10000000149011612f, 0.0f);
    }

    botw::GuestLocal<Matrix34Raw> out_mtx;
    out_mtx->m[0] = detail::readField<f32>(this, 0x28);
    out_mtx->m[1] = detail::readField<f32>(this, 0x2c);
    out_mtx->m[2] = detail::readField<f32>(this, 0x30);
    out_mtx->m[3] = static_cast<f32>(pos->x);
    out_mtx->m[4] = detail::readField<f32>(this, 0x34);
    out_mtx->m[5] = detail::readField<f32>(this, 0x38);
    out_mtx->m[6] = detail::readField<f32>(this, 0x3c);
    out_mtx->m[7] = static_cast<f32>(pos->y);
    out_mtx->m[8] = detail::readField<f32>(this, 0x40);
    out_mtx->m[9] = detail::readField<f32>(this, 0x44);
    out_mtx->m[10] = detail::readField<f32>(this, 0x48);
    out_mtx->m[11] = static_cast<f32>(pos->z);
    botw::abi::call<void>(0x0344b07cu, ctrl, out_mtx.ptr());

    if (botw::abi::call<bool>(0x03794838u, this, 0u, 0u)) {
        detail::writeField<u8>(this, 0x14, 1);
        detail::setFinished(this);

        if (detail::readGlobal<u32>(0x10488f34u) == 0) {
            detail::writeGlobal<u32>(0x10488f34u, 1u);
            detail::writeGlobal<u32>(0x10488f38u, 0x1005f7e4u);
        }

        void* cur_actor = detail::ptrOf(mActor);
        if (cur_actor != nullptr &&
            detail::vcallAt<bool>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x10488f38u))) {
            u32 flags = detail::readField<u32>(cur_actor, 0xea4);
            if ((flags & 0x00040000u) != 0) {
                u16 state_bits = detail::readField<u16>(cur_actor, 0xec8);
                detail::writeField<u32>(cur_actor, 0xea4, flags & ~0x00040000u);
                detail::writeField<u32>(cur_actor, 0xea0, 1u);
                detail::writeField<u16>(cur_actor, 0xec8, static_cast<u16>(state_bits | 0x0100u));
            }
        }
    }
}

void GanonChangeState::loadParams_() { getDynamicParam(&mTargetPos_d, "TargetPos"); }

bool GanonChangeState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f94u, 0x10488f90u, 0x1005f794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f784u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f774u>>(type);
}

BOTW_EXPORT(0x0223f090, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223f388, &GanonChangeState::calc_);
BOTW_EXPORT(0x0223fc78, &GanonChangeState::loadParams_);
BOTW_EXPORT(0x02240370, &GanonChangeState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
