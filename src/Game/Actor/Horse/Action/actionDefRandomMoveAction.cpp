// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefRandomMoveAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

struct DefRandomMoveCtrlView {
    BOTW_PAD(0x00, 0x34);
    sead::Vector3f mVec34{};
};
BOTW_CHECK_OFFSET(DefRandomMoveCtrlView, mVec34, 0x34);

struct DefRandomMoveBodyView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mFieldC{};
};
BOTW_CHECK_OFFSET(DefRandomMoveBodyView, mFieldC, 0x0c);

struct DefRandomMoveMtx33 {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(DefRandomMoveMtx33, 0x24);

f32 invSqrtFast(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    constexpr f32 kThree = 3.0f;
    constexpr f32 kHalf = 0.5f;
    return std::fmaf(-est * est, x, kThree) * (est * kHalf);
}

f32 randomUnitF32(void* rng) {
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    return std::bit_cast<f32>((r >> 9u) | 0x3f800000u) - 1.0f;
}

void mulMtx33Vec3(f32& out_x, f32& out_y, f32& out_z, const DefRandomMoveMtx33& m, f32 vx, f32 vy,
                  f32 vz) {
    const f32 nx =
        std::fmaf(static_cast<f32>(m.m[0][2]), vz,
                  std::fmaf(static_cast<f32>(m.m[0][0]), vx, static_cast<f32>(m.m[0][1]) * vy));
    const f32 ny =
        std::fmaf(static_cast<f32>(m.m[1][2]), vz,
                  std::fmaf(static_cast<f32>(m.m[1][0]), vx, static_cast<f32>(m.m[1][1]) * vy));
    const f32 nz =
        std::fmaf(static_cast<f32>(m.m[2][2]), vz,
                  std::fmaf(static_cast<f32>(m.m[2][0]), vx, static_cast<f32>(m.m[2][1]) * vy));
    out_x = nx;
    out_y = ny;
    out_z = nz;
}

} // namespace

void DefRandomMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr f32 kZero = 0.0f;
    constexpr f32 kStepScale = 0.1f;
    constexpr f32 kTwoPi = 6.2831854820251465f;
    constexpr f32 kNegPi = -3.1415927410125732f;
    constexpr f32 kCheckHeight = 3.5f;
    constexpr f32 kSpeedScale = 30.0f;
    constexpr f32 kMaxFiniteF32 = 3.4028234663852886e+38f;
    constexpr f32 kFallbackTurnLimit = 1000000.0f;
    constexpr u32 kRandomGlobal = 0x1046c948u;
    constexpr u32 kNavCheckMgrGlobal = 0x1046fe50u;
    constexpr u32 kWalkNameAddr = 0x102a703cu;

    botw::abi::call<void>(0x0311638cu, this, params);
    void* actor_before = detail::ptrOf(mActor);
    void* ctrl = detail::vcallAt<void*>(actor_before, 0xe8, 0x16c);

    const bool use_base_pos = detail::readBool(*mIsUseBasepos_s);
    void* actor_cur = detail::ptrOf(mActor);
    if (use_base_pos) {
        const void* base = detail::ptrOf(mBasePos_d);
        detail::writeField<u32>(this, 0x58, detail::readField<u32>(base, 0x00));
        detail::writeField<u32>(this, 0x5c, detail::readField<u32>(base, 0x04));
        detail::writeField<u32>(this, 0x60, detail::readField<u32>(base, 0x08));
    } else {
        void* actor_base = detail::ptrOf(mActor);
        detail::writeField<u32>(this, 0x58, detail::readField<u32>(actor_base, 0x204));
        detail::writeField<u32>(this, 0x5c, detail::readField<u32>(actor_base, 0x214));
        detail::writeField<u32>(this, 0x60, detail::readField<u32>(actor_base, 0x224));
    }
    detail::writeField<u32>(this, 0x64, detail::readField<u32>(actor_cur, 0x204));
    detail::writeField<u32>(this, 0x68, detail::readField<u32>(actor_cur, 0x214));
    detail::writeField<u32>(this, 0x6c, detail::readField<u32>(actor_cur, 0x224));

    for (s32 attempt = 0; attempt < 10; ++attempt) {
        f32 cand_x = std::bit_cast<f32>(detail::readField<u32>(this, 0x64));
        f32 cand_y = std::bit_cast<f32>(detail::readField<u32>(this, 0x68));
        f32 cand_z = std::bit_cast<f32>(detail::readField<u32>(this, 0x6c));

        for (s32 retry = 0; retry < 5; ++retry) {
            f32 dir_x = kZero;
            f32 dir_y = kZero;
            f32 dir_z = 1.0f;

            const f32 yaw =
                std::fmaf(randomUnitF32(detail::readGlobalPtr(kRandomGlobal)), kTwoPi, kNegPi);
            botw::GuestLocal<sead::Vector3f> rot_vec{};
            rot_vec->x = kZero;
            rot_vec->y = yaw;
            rot_vec->z = kZero;
            botw::GuestLocal<DefRandomMoveMtx33> rot_mtx{};
            botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), rot_vec.ptr());
            mulMtx33Vec3(dir_x, dir_y, dir_z, *rot_mtx.ptr(), dir_x, dir_y, dir_z);

            const f32 radius_limit = static_cast<f32>(*detail::ptrOf(mRadiusLimit_s));
            const f32 rand_dist =
                randomUnitF32(detail::readGlobalPtr(kRandomGlobal)) * radius_limit;
            detail::writeField<f32>(this, 0x54, rand_dist);

            cand_x = detail::readField<f32>(this, 0x58) + dir_x * rand_dist;
            cand_y = detail::readField<f32>(this, 0x5c) + dir_y * rand_dist;
            cand_z = detail::readField<f32>(this, 0x60) + dir_z * rand_dist;

            f32 delta_x = cand_x - detail::readField<f32>(this, 0x64);
            f32 delta_y = cand_y - detail::readField<f32>(this, 0x68);
            f32 delta_z = cand_z - detail::readField<f32>(this, 0x6c);
            const f32 len_sq =
                std::fmaf(delta_z, delta_z, std::fmaf(delta_x, delta_x, delta_y * delta_y));
            f32 dist = len_sq;
            if (len_sq > kZero) {
                const f32 inv = invSqrtFast(len_sq);
                delta_x *= inv;
                delta_y *= inv;
                delta_z *= inv;
                dist = len_sq * inv;
            }

            bool accepted = false;
            if (!(dist < static_cast<f32>(*detail::ptrOf(mMinMoveDistance_s)))) {
                void* actor_dir = detail::ptrOf(mActor);
                const f32 fx = detail::readField<f32>(actor_dir, 0x200);
                const f32 fy = detail::readField<f32>(actor_dir, 0x210);
                const f32 fz = detail::readField<f32>(actor_dir, 0x220);
                const f32 dot_xy = (fx * delta_x) + (fy * delta_y);
                const f32 dot = std::fmaf(fz, delta_z, dot_xy);
                const f32 cos_limit = botw::abi::call<f32>(
                    0x04210d48u, static_cast<f32>(*detail::ptrOf(mMaxMoveAngle_s)));
                if (dot > cos_limit) {
                    const f32 max_dist = static_cast<f32>(*detail::ptrOf(mMaxMoveDistance_s));
                    if (dist > max_dist) {
                        cand_x = detail::readField<f32>(this, 0x64) + delta_x * max_dist;
                        cand_y = detail::readField<f32>(this, 0x68) + delta_y * max_dist;
                        cand_z = detail::readField<f32>(this, 0x6c) + delta_z * max_dist;
                    }
                    accepted = true;
                }
            }

            if (accepted)
                break;

            if (retry == 4) {
                const f32 max_angle = static_cast<f32>(*detail::ptrOf(mMaxMoveAngle_s));
                const f32 min_angle = -max_angle;
                const f32 angle_span = max_angle - min_angle;
                const f32 fallback_yaw = std::fmaf(
                    randomUnitF32(detail::readGlobalPtr(kRandomGlobal)), angle_span, min_angle);
                botw::GuestLocal<sead::Vector3f> fallback_rot{};
                fallback_rot->x = kZero;
                fallback_rot->y = fallback_yaw;
                fallback_rot->z = kZero;
                botw::GuestLocal<DefRandomMoveMtx33> fallback_mtx{};
                botw::abi::call<void>(0x020344ecu, fallback_mtx.ptr(), fallback_rot.ptr());

                void* actor_fb = detail::ptrOf(mActor);
                const f32 min_dist = static_cast<f32>(*detail::ptrOf(mMinMoveDistance_s));
                f32 rx = detail::readField<f32>(actor_fb, 0x200) * min_dist;
                f32 ry = detail::readField<f32>(actor_fb, 0x210) * min_dist;
                f32 rz = detail::readField<f32>(actor_fb, 0x220) * min_dist;
                mulMtx33Vec3(rx, ry, rz, *fallback_mtx.ptr(), rx, ry, rz);

                cand_x = detail::readField<f32>(this, 0x64) + rx;
                cand_y = detail::readField<f32>(this, 0x68) + ry;
                cand_z = detail::readField<f32>(this, 0x6c) + rz;
                detail::writeField<f32>(this, 0x44, rz);
            }
        }

        const f32 start_y = detail::readField<f32>(this, 0x68);
        detail::writeField<f32>(this, 0x70, cand_x);
        detail::writeField<f32>(this, 0x74, start_y);
        detail::writeField<f32>(this, 0x78, cand_z);

        f32 move_x = detail::readField<f32>(this, 0x70) - detail::readField<f32>(this, 0x64);
        f32 move_y = detail::readField<f32>(this, 0x74) - start_y;
        f32 move_z = detail::readField<f32>(this, 0x78) - detail::readField<f32>(this, 0x6c);
        const f32 move_sq = std::fmaf(move_z, move_z, std::fmaf(move_x, move_x, move_y * move_y));
        detail::writeField<f32>(this, 0x44, move_x);
        detail::writeField<f32>(this, 0x48, move_y);
        detail::writeField<f32>(this, 0x4c, move_z);
        if (move_sq > kZero) {
            const f32 inv = invSqrtFast(move_sq);
            detail::writeField<f32>(this, 0x44, detail::readField<f32>(this, 0x44) * inv);
            detail::writeField<f32>(this, 0x48, detail::readField<f32>(this, 0x48) * inv);
            detail::writeField<f32>(this, 0x4c, detail::readField<f32>(this, 0x4c) * inv);
        }

        const f32 max_speed = static_cast<f32>(*detail::ptrOf(mMaxMoveSpeed_s));
        f32 min_speed = static_cast<f32>(*detail::ptrOf(mMinMoveSpeed_s));
        if (min_speed > max_speed)
            min_speed = max_speed;
        const f32 speed_span = max_speed - min_speed;
        const f32 speed =
            std::fmaf(randomUnitF32(detail::readGlobalPtr(kRandomGlobal)), speed_span, min_speed);
        detail::writeField<f32>(this, 0x50, speed);

        void* nav_mgr = detail::readGlobalPtr(kNavCheckMgrGlobal);
        if (nav_mgr != nullptr &&
            botw::abi::call<s32>(0x0347ca9cu, nav_mgr, detail::fieldPtr(this, 0x64),
                                 detail::fieldPtr(this, 0x70), 0u, kCheckHeight) != 0) {
            if (ctrl != nullptr) {
                void* actor_ok = detail::ptrOf(mActor);
                botw::GuestLocal<sead::Vector3f> front{};
                detail::writeField<u32>(front.ptr(), 0x00, detail::readField<u32>(actor_ok, 0x200));
                detail::writeField<u32>(front.ptr(), 0x04, detail::readField<u32>(actor_ok, 0x210));
                detail::writeField<u32>(front.ptr(), 0x08, detail::readField<u32>(actor_ok, 0x220));
                botw::abi::call<void>(0x03467cfcu, ctrl, front.ptr());

                const f32 scaled_speed = detail::readField<f32>(this, 0x50) * kSpeedScale;
                if (std::fabs(scaled_speed) <= kMaxFiniteF32 && scaled_speed >= kZero) {
                    void* lock = detail::fieldPtr(ctrl, 0x198);
                    botw::abi::call<void>(0x030bb668u, lock);
                    detail::writeField<u32>(ctrl, 0x270, std::bit_cast<u32>(scaled_speed));
                    detail::writeField<u32>(ctrl, 0x1d4,
                                            detail::readField<u32>(ctrl, 0x1d4) | 0x400u);
                    botw::abi::call<void>(0x030bb69cu, lock);
                }

                void* ctrl_sub = detail::readPtr(ctrl, 0x04);
                f32 turn_limit = detail::readField<f32>(ctrl_sub, 0x5c);
                turn_limit = turn_limit + turn_limit;
                void* ctrl_cfg = detail::readPtr(ctrl_sub, 0x78);
                if (!(turn_limit < detail::readField<f32>(ctrl_cfg, 0x08))) {
                    if (!(std::fabs(turn_limit) <= kMaxFiniteF32))
                        turn_limit = kFallbackTurnLimit;
                    void* lock = detail::fieldPtr(ctrl, 0x198);
                    botw::abi::call<void>(0x030bb668u, lock);
                    detail::writeField<u32>(ctrl, 0x274, std::bit_cast<u32>(turn_limit));
                    detail::writeField<u32>(ctrl, 0x1d4,
                                            detail::readField<u32>(ctrl, 0x1d4) | 0x800u);
                    botw::abi::call<void>(0x030bb69cu, lock);
                }
            }

            detail::writeField<u8>(this, 0x0b,
                                   static_cast<u8>(detail::readField<u8>(this, 0x0b) | 0x04u));
            void* as_model = detail::readPtr(detail::ptrOf(mActor), 0x394);
            botw::GuestLocal<sead::SafeString> walk_name(
                sead::SafeString::fromGuestAddr(kWalkNameAddr));
            botw::abi::call<void>(0x0370dcf8u, as_model, walk_name.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);
            return;
        }

        if (attempt == 9) {
            void* actor_fail = detail::ptrOf(mActor);
            const f32 step_x = detail::readField<f32>(actor_fail, 0x200) * kStepScale;
            const f32 step_y = detail::readField<f32>(actor_fail, 0x210) * kStepScale;
            const f32 step_z = detail::readField<f32>(actor_fail, 0x220) * kStepScale;
            detail::writeField<f32>(this, 0x70, detail::readField<f32>(this, 0x64) + step_x);
            detail::writeField<f32>(this, 0x74, detail::readField<f32>(this, 0x68) + step_y);
            detail::writeField<f32>(this, 0x78, detail::readField<f32>(this, 0x6c) + step_z);
            detail::setFailed(this);
            return;
        }
    }
}

void DefRandomMoveAction::calc_() {
    if (detail::vcallAt<s32>(this, 0x0c, 0x2c) != 0)
        return;
    if (detail::vcallAt<s32>(this, 0x0c, 0x24) != 0)
        return;
    auto* ctrl = botw::abi::call<DefRandomMoveCtrlView*>(0x037966a8u, detail::ptrOf(mActor));
    auto* body = detail::vcallAt<DefRandomMoveBodyView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }
    if (body && static_cast<s32>(body->mFieldC) != 0) {
        botw::abi::call<void>(0x031164c8u, this);
        botw::abi::call<void>(0x0344b2bcu, ctrl, &ctrl->mVec34);
    } else {
        botw::abi::call<void>(0x03448b44u, ctrl, detail::readGlobal<f32>(0x102a7010u));
    }
}

void DefRandomMoveAction::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mRadiusLimit_s, "RadiusLimit");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mMinMoveSpeed_s, "MinMoveSpeed");
    getStaticParam(&mMaxMoveDistance_s, "MaxMoveDistance");
    getStaticParam(&mMinMoveDistance_s, "MinMoveDistance");
    getStaticParam(&mMaxMoveAngle_s, "MaxMoveAngle");
    getStaticParam(&mIsUseBasepos_s, "IsUseBasepos");
    getDynamicParam(&mBasePos_d, "BasePos");
}

bool DefRandomMoveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcf0u, 0x10492cccu, 0x102a7000u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x102a6ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6fd0u>>(type);
}

void DefRandomMoveAction::leave_() { botw::abi::tail_call<void>(0x03116c10u, this); }

BOTW_EXPORT(0x032bf4bc, &DefRandomMoveAction::enter_);
BOTW_EXPORT(0x032bffe4, &DefRandomMoveAction::calc_);
BOTW_EXPORT(0x032c00e0, &DefRandomMoveAction::leave_);
BOTW_EXPORT(0x032c00e4, &DefRandomMoveAction::loadParams_);

BOTW_EXPORT(0x032c041c, &DefRandomMoveAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c06a8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
