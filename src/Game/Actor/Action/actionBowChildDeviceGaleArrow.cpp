// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildDeviceGaleArrow.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::action {

namespace {

f32 getGaleArrowDelta() {
    void* vfr = detail::readGlobalPtr(0x1047c258u);
    const u32 core = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    return detail::readField<f32>(detail::readPtr(vfr, offset), 0);
}

f32 invSqrtGaleArrow(f32 x) {
    const f32 half = detail::readGlobal<f32>(0x10027d6cu);
    const f32 three = detail::readGlobal<f32>(0x10027d70u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 est_sq = est * est;
    const f32 half_est = est * half;
    const f32 corr = -std::fmaf(est_sq, x, -three);
    return corr * half_est;
}

std::array<f32, 3> mulMat3Vec3(const std::array<f32, 9>& m, const std::array<f32, 3>& v) {
    return {
        std::fmaf(m[2], v[2], std::fmaf(m[0], v[0], m[1] * v[1])),
        std::fmaf(m[5], v[2], std::fmaf(m[3], v[0], m[4] * v[1])),
        std::fmaf(m[8], v[2], std::fmaf(m[6], v[0], m[7] * v[1])),
    };
}

} // namespace

bool BowChildDeviceGaleArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ad0u, 0x10487accu, 0x10027d18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027d08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027cf8u>>(type);
}

bool BowChildDeviceGaleArrow::init_(sead::Heap* heap) { return true; }

void BowChildDeviceGaleArrow::calc_() {
    constexpr actor::RuntimeType kActorType{0x10485cd8u, 0x10485cdcu, 0x10027d28u};
    void* parent_link = detail::ptrOf(mParentActor_d);
    if (parent_link == nullptr)
        return;

    void* parent = botw::abi::call<void*>(0x0378de50u, parent_link, 0u, 0u);
    if (actor::dynamicCast<void, kActorType>(parent) == nullptr)
        return;

    parent = botw::abi::call<void*>(0x0378de50u, parent_link, 0u, 0u);
    parent = actor::dynamicCast<void, kActorType>(parent);
    if (actor::dynamicCast<void, kActorType>(parent) == nullptr)
        return;

    if (mIsEnding != 0u) {
        mIsEnding = 0u;
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10027d88u), 0u, 0u, 0u,
                              detail::readGlobal<f32>(0x10027d50u));
    }

    const f32 eps = detail::readGlobal<f32>(0x10027d54u);
    if (static_cast<u32>(mState) == 2u) {
        botw::abi::call<void>(0x037924b4u, &mTimer);
        if (!(static_cast<f32>(mTimer) > eps))
            setFinished();
        return;
    }

    const f32 dt_accel = getGaleArrowDelta();
    const f32 accel = detail::readField<f32>(detail::ptrOf(mRotateAccel_s), 0);
    f32 rot_speed = std::fmaf(accel, dt_accel, static_cast<f32>(mRotateSpeed));
    mRotateSpeed = rot_speed;
    const f32 max_rot_speed = detail::readField<f32>(detail::ptrOf(mRotateSpeedMax_s), 0);
    rot_speed = (max_rot_speed - rot_speed >= 0.0f) ? rot_speed : max_rot_speed;
    mRotateSpeed = rot_speed;

    const f32 dt_angle = getGaleArrowDelta();
    mAngle = std::fmaf(static_cast<f32>(mRotateSpeed), dt_angle, static_cast<f32>(mAngle));

    const f32 dt_spin = getGaleArrowDelta();
    const f32 wrap = detail::readGlobal<f32>(0x10027d58u);
    f32 spin_angle =
        std::fmaf(static_cast<f32>(mRotateSpeed), dt_spin, static_cast<f32>(mSpinAngle));
    f32 angle = static_cast<f32>(mAngle);
    const bool wrap_angle = !(angle < wrap);
    mSpinAngle = spin_angle;
    if (wrap_angle) {
        angle -= wrap;
        spin_angle = static_cast<f32>(mSpinAngle);
        mAngle = angle;
    }
    if (!(spin_angle < wrap))
        mSpinAngle = spin_angle - wrap;

    const f32 zero = detail::readGlobal<f32>(0x10027d38u);
    const u32 zero_bits = detail::readGlobal<u32>(0x10027d38u);
    if (static_cast<u32>(mState) == 1u &&
        !(static_cast<f32>(mAngle) < detail::readGlobal<f32>(0x10027d5cu))) {
        mState = 2u;
        const u32 timer_bits = detail::readGlobal<u32>(0x10027d60u);
        const u32 rate_bits = detail::readGlobal<u32>(0x10027d50u);
        detail::writeField<u32>(this, 0x48, timer_bits);
        detail::writeField<u32>(this, 0x4c, timer_bits);
        detail::writeField<u32>(this, 0x50, rate_bits);

        void* body = detail::readPtr(detail::ptrOf(mActor), 0xf4);
        if (body != nullptr) {
            botw::GuestLocal<std::array<be<f32>, 4>> quat{};
            botw::abi::call<void>(0x03488b40u, quat.ptr(), body);
            const f32 speed_raw = botw::abi::call<f32>(0x03c6fcf0u, quat.ptr());
            const std::array<f32, 3> base_vel = {
                zero, speed_raw * detail::readGlobal<f32>(0x10027d64u), zero};

            const s32 id = detail::readField<s32>(detail::ptrOf(mID_d), 0);
            const u64 id_bits =
                (static_cast<u64>(0x43300000u) << 32) | (static_cast<u32>(id - 2) ^ 0x80000000u);
            const f32 id_diff = static_cast<f32>(std::bit_cast<f64>(id_bits) -
                                                 detail::readGlobal<f64>(0x10027d40u));
            botw::GuestLocal<std::array<be<f32>, 3>> euler{};
            detail::writeField<u32>(euler.ptr(), 0x0, zero_bits);
            detail::writeField<u32>(euler.ptr(), 0x4, zero_bits);
            (*euler)[2] = detail::readGlobal<f32>(0x10027d68u) * id_diff;

            botw::GuestLocal<std::array<be<f32>, 9>> rot_mtx{};
            botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), euler.ptr());
            std::array<f32, 9> m{};
            for (u32 i = 0; i < 9u; ++i)
                m[i] = static_cast<f32>((*rot_mtx)[i]);
            const auto out_vel_f = mulMat3Vec3(m, base_vel);
            botw::GuestLocal<std::array<be<f32>, 3>> out_vel{};
            for (u32 i = 0; i < 3u; ++i)
                (*out_vel)[i] = out_vel_f[i];

            botw::abi::call<void>(0x03489708u, body, out_vel.ptr(), eps);
            botw::abi::call<void>(0x03489868u, body, detail::globalPtr(0x10549dd0u), eps);
        }
        return;
    }

    botw::GuestLocal<std::array<be<f32>, 12>> parent_mtx{};
    detail::copyWords(parent_mtx.ptr(), detail::fieldPtr(parent, 0x1f8), 12u);

    std::array<f32, 9> parent_rot{};
    parent_rot[0] = detail::readField<f32>(parent_mtx.ptr(), 0x00);
    parent_rot[1] = detail::readField<f32>(parent_mtx.ptr(), 0x04);
    parent_rot[2] = detail::readField<f32>(parent_mtx.ptr(), 0x08);
    parent_rot[3] = detail::readField<f32>(parent_mtx.ptr(), 0x10);
    parent_rot[4] = detail::readField<f32>(parent_mtx.ptr(), 0x14);
    parent_rot[5] = detail::readField<f32>(parent_mtx.ptr(), 0x18);
    parent_rot[6] = detail::readField<f32>(parent_mtx.ptr(), 0x20);
    parent_rot[7] = detail::readField<f32>(parent_mtx.ptr(), 0x24);
    parent_rot[8] = detail::readField<f32>(parent_mtx.ptr(), 0x28);

    void* model = detail::readPtr(parent, 0x330);
    if (model != nullptr) {
        botw::GuestLocal<sead::SafeString> bone_name;
        detail::writeField<u32>(bone_name.ptr(), 0x0, 0x10027d80u);
        detail::writeField<u32>(bone_name.ptr(), 0x4, 0x10263910u);
        const u32 key_raw = botw::abi::call<u32>(0x03985f28u, model, bone_name.ptr());
        const s32 unit_idx = static_cast<s32>(key_raw) >> 16;
        const s32 bone_idx = static_cast<s32>(static_cast<s16>(key_raw));
        const u32 unit_num = detail::readField<u32>(model, 0x1c);
        void* unit_entry = nullptr;
        if (static_cast<u32>(unit_idx) < unit_num) {
            void* units = detail::readPtr(model, 0x24);
            unit_entry = detail::readPtr(units, unit_idx * 4);
        }
        void* unit = detail::readPtr(unit_entry, 0);
        detail::vcallAt<void>(unit, 0x74, 0x74, parent_mtx.ptr(), bone_idx);
    }

    const std::array<f32, 3> bone_pos = {
        detail::readField<f32>(parent_mtx.ptr(), 0x0c),
        detail::readField<f32>(parent_mtx.ptr(), 0x1c),
        detail::readField<f32>(parent_mtx.ptr(), 0x2c),
    };
    const void* center_ptr = detail::ptrOf(mCenterOffset_s);
    const std::array<f32, 3> center_off = {
        detail::readField<f32>(center_ptr, 0x0),
        detail::readField<f32>(center_ptr, 0x4),
        detail::readField<f32>(center_ptr, 0x8),
    };
    const auto center_world = mulMat3Vec3(parent_rot, center_off);
    std::array<f32, 3> target_pos = {
        center_world[0] + bone_pos[0],
        center_world[1] + bone_pos[1],
        center_world[2] + bone_pos[2],
    };

    botw::GuestLocal<std::array<be<f32>, 3>> orbit_euler{};
    detail::writeField<u32>(orbit_euler.ptr(), 0x0, zero_bits);
    detail::writeField<u32>(orbit_euler.ptr(), 0x4, zero_bits);
    detail::writeField<u32>(orbit_euler.ptr(), 0x8, detail::readField<u32>(this, 0x38));
    botw::GuestLocal<std::array<be<f32>, 9>> orbit_mtx{};
    botw::abi::call<void>(0x020344ecu, orbit_mtx.ptr(), orbit_euler.ptr());

    std::array<f32, 9> om{};
    for (u32 i = 0; i < 9u; ++i)
        om[i] = static_cast<f32>((*orbit_mtx)[i]);
    const std::array<f32, 3> local_dir = {
        zero, detail::readField<f32>(detail::ptrOf(mRotateOffset_s), 0), zero};
    const auto dir_world = mulMat3Vec3(parent_rot, mulMat3Vec3(om, local_dir));
    target_pos[0] += dir_world[0];
    target_pos[1] += dir_world[1];
    target_pos[2] += dir_world[2];

    void* actor = detail::ptrOf(mActor);
    const std::array<f32, 3> actor_pos = {
        detail::readField<f32>(actor, 0x204),
        detail::readField<f32>(actor, 0x214),
        detail::readField<f32>(actor, 0x224),
    };
    f32 dx = target_pos[0] - actor_pos[0];
    f32 dy = target_pos[1] - actor_pos[1];
    f32 dz = target_pos[2] - actor_pos[2];
    f32 dist = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (dist > zero) {
        const f32 inv = invSqrtGaleArrow(dist);
        dx *= inv;
        dy *= inv;
        dz *= inv;
        dist *= inv;
    }

    const f32 dt_speed = getGaleArrowDelta();
    const f32 decay =
        botw::abi::call<f32>(0x0202356cu, detail::readGlobal<f32>(0x10027d74u), dt_speed);
    const f32 blend = detail::readGlobal<f32>(0x10027d78u) - decay;
    const f32 max_move_speed = detail::readField<f32>(detail::ptrOf(mMaxMoveSpeed_s), 0);
    f32 move_speed = static_cast<f32>(mMoveSpeed);
    move_speed = std::fmaf(max_move_speed - move_speed, blend, move_speed);
    mMoveSpeed = move_speed;
    const f32 clamped_speed = (move_speed - dist >= 0.0f) ? dist : move_speed;

    const f32 dt_move = getGaleArrowDelta();
    const f32 step = clamped_speed * dt_move;
    const std::array<f32, 3> next_pos = {
        std::fmaf(dx, step, actor_pos[0]),
        std::fmaf(dy, step, actor_pos[1]),
        std::fmaf(dz, step, actor_pos[2]),
    };

    botw::GuestLocal<std::array<be<f32>, 3>> spin_euler{};
    detail::writeField<u32>(spin_euler.ptr(), 0x0, detail::readField<u32>(this, 0x44));
    detail::writeField<u32>(spin_euler.ptr(), 0x4, detail::readGlobal<u32>(0x10027d7cu));
    detail::writeField<u32>(spin_euler.ptr(), 0x8, zero_bits);
    botw::GuestLocal<std::array<be<f32>, 9>> spin_mtx{};
    botw::abi::call<void>(0x020344ecu, spin_mtx.ptr(), spin_euler.ptr());

    std::array<f32, 9> sm{};
    for (u32 i = 0; i < 9u; ++i)
        sm[i] = static_cast<f32>((*spin_mtx)[i]);

    botw::GuestLocal<std::array<be<f32>, 12>> out_mtx{};
    for (u32 row = 0; row < 3u; ++row) {
        const u32 r = row * 3u;
        const u32 o = row * 4u;
        (*out_mtx)[o + 0] = std::fmaf(sm[6], parent_rot[r + 2],
                                      std::fmaf(sm[3], parent_rot[r + 1], sm[0] * parent_rot[r]));
        (*out_mtx)[o + 1] = std::fmaf(sm[7], parent_rot[r + 2],
                                      std::fmaf(sm[4], parent_rot[r + 1], sm[1] * parent_rot[r]));
        (*out_mtx)[o + 2] = std::fmaf(parent_rot[r + 2], sm[8],
                                      std::fmaf(parent_rot[r], sm[2], parent_rot[r + 1] * sm[5]));
        (*out_mtx)[o + 3] = next_pos[row];
    }

    void* body = detail::readPtr(detail::ptrOf(mActor), 0xf4);
    if (body != nullptr)
        botw::abi::call<void>(0x03489a80u, body, out_mtx.ptr(), eps);
}

void BowChildDeviceGaleArrow::leave_() {}

void BowChildDeviceGaleArrow::loadParams_() {
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mRotateSpeedMax_s, "RotateSpeedMax");
    getStaticParam(&mRotateAccel_s, "RotateAccel");
    getStaticParam(&mRotateOffset_s, "RotateOffset");
    getStaticParam(&mCenterOffset_s, "CenterOffset");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

bool BowChildDeviceGaleArrow::handleMessage_(const ksys::Message* message) {
    constexpr u32 kShootMessage = 0x08000052u;
    constexpr u32 kEndMessage = 0x08000051u;
    if (message == nullptr || actor::hasReceiverIndex(message))
        return false;
    if (actor::getMessageType(message) == kShootMessage) {
        mState = 1;
        return true;
    }
    if (actor::getMessageType(message) == kEndMessage) {
        mIsEnding = 1;
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02129308, &BowChildDeviceGaleArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02127ab8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02127b0c, &BowChildDeviceGaleArrow::init_);
BOTW_EXPORT(0x02127b84, &BowChildDeviceGaleArrow::calc_);
BOTW_EXPORT(0x0212879c, &BowChildDeviceGaleArrow::leave_);
BOTW_EXPORT(0x021287a0, &BowChildDeviceGaleArrow::loadParams_);
BOTW_EXPORT(0x02128bc4, &BowChildDeviceGaleArrow::handleMessage_);

} // namespace uking::action
