// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildDeviceNormal.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr u32 kTurnCtrlInit = 0x02b7f8a0u;
constexpr u32 kTurnCtrlUpdate = 0x02b808c8u;
constexpr u32 kResolveActorLink = 0x0378de50u;
constexpr u32 kGetTargetOffsetPos = 0x021298c8u;
constexpr u32 kMakeMtx33FromEuler = 0x020344ecu;
constexpr u32 kSinScalar = 0x02034470u;
constexpr u32 kChaseFloat = 0x02034490u;
constexpr u32 kUpdateTimer = 0x037924b4u;
constexpr u32 kApplyPhysMtx = 0x03489a80u;
constexpr u32 kCheckActorFlag2c1b5c4 = 0x02c1b5c4u;
constexpr u32 kGetCurrentCoreId = 0x020077c4u;

constexpr u32 kParentRttiInitFlag = 0x10485cd8u;
constexpr u32 kParentRttiType = 0x10485cdcu;
constexpr u32 kParentRttiStr = 0x10027f34u;
constexpr u32 kParentSubRttiInitFlag = 0x10487aa4u;
constexpr u32 kParentSubRttiType = 0x10487aa0u;
constexpr u32 kParentSubRttiStr = 0x10027f74u;
constexpr u32 kVibOffsetTableAddr = 0x104a0710u;

inline void writeVec3(void* dst, f32 x, f32 y, f32 z) {
    detail::writeField<f32>(dst, 0x0, x);
    detail::writeField<f32>(dst, 0x4, y);
    detail::writeField<f32>(dst, 0x8, z);
}

inline void mulMtx33Vec3(const void* mtx, f32 x, f32 y, f32 z, f32& ox, f32& oy, f32& oz) {
    const f32 m00 = detail::readField<f32>(mtx, 0x00);
    const f32 m01 = detail::readField<f32>(mtx, 0x04);
    const f32 m02 = detail::readField<f32>(mtx, 0x08);
    const f32 m10 = detail::readField<f32>(mtx, 0x0c);
    const f32 m11 = detail::readField<f32>(mtx, 0x10);
    const f32 m12 = detail::readField<f32>(mtx, 0x14);
    const f32 m20 = detail::readField<f32>(mtx, 0x18);
    const f32 m21 = detail::readField<f32>(mtx, 0x1c);
    const f32 m22 = detail::readField<f32>(mtx, 0x20);
    ox = std::fmaf(m02, z, std::fmaf(m00, x, m01 * y));
    oy = std::fmaf(m12, z, std::fmaf(m10, x, m11 * y));
    oz = std::fmaf(m22, z, std::fmaf(m20, x, m21 * y));
}

inline void mulMtx33InPlace(void* lhs, const void* rhs) {
    f32 out[9]{};
    const f32 a00 = detail::readField<f32>(rhs, 0x00);
    const f32 a01 = detail::readField<f32>(rhs, 0x04);
    const f32 a02 = detail::readField<f32>(rhs, 0x08);
    const f32 a10 = detail::readField<f32>(rhs, 0x0c);
    const f32 a11 = detail::readField<f32>(rhs, 0x10);
    const f32 a12 = detail::readField<f32>(rhs, 0x14);
    const f32 a20 = detail::readField<f32>(rhs, 0x18);
    const f32 a21 = detail::readField<f32>(rhs, 0x1c);
    const f32 a22 = detail::readField<f32>(rhs, 0x20);
    for (s32 r = 0; r < 3; ++r) {
        const s32 off = r * 12;
        const f32 b0 = detail::readField<f32>(lhs, off + 0);
        const f32 b1 = detail::readField<f32>(lhs, off + 4);
        const f32 b2 = detail::readField<f32>(lhs, off + 8);
        out[r * 3 + 0] = std::fmaf(b2, a20, std::fmaf(b0, a00, b1 * a10));
        out[r * 3 + 1] = std::fmaf(b2, a21, std::fmaf(b0, a01, b1 * a11));
        out[r * 3 + 2] = std::fmaf(b2, a22, std::fmaf(b0, a02, b1 * a12));
    }
    for (s32 i = 0; i < 9; ++i) {
        detail::writeField<f32>(lhs, i * 4, out[i]);
    }
}

inline void writeMtx34From33AndPos(void* dst, const void* rot33, f32 px, f32 py, f32 pz) {
    detail::writeField<u32>(dst, 0x00, detail::readField<u32>(rot33, 0x00));
    detail::writeField<u32>(dst, 0x04, detail::readField<u32>(rot33, 0x04));
    detail::writeField<u32>(dst, 0x08, detail::readField<u32>(rot33, 0x08));
    detail::writeField<f32>(dst, 0x0c, px);
    detail::writeField<u32>(dst, 0x10, detail::readField<u32>(rot33, 0x0c));
    detail::writeField<u32>(dst, 0x14, detail::readField<u32>(rot33, 0x10));
    detail::writeField<u32>(dst, 0x18, detail::readField<u32>(rot33, 0x14));
    detail::writeField<f32>(dst, 0x1c, py);
    detail::writeField<u32>(dst, 0x20, detail::readField<u32>(rot33, 0x18));
    detail::writeField<u32>(dst, 0x24, detail::readField<u32>(rot33, 0x1c));
    detail::writeField<u32>(dst, 0x28, detail::readField<u32>(rot33, 0x20));
    detail::writeField<f32>(dst, 0x2c, pz);
}

inline void normalizeDir(f32& x, f32& y, f32& z, f32& out_len) {
    const f32 len_sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    out_len = len_sq;
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        x *= inv;
        y *= inv;
        z *= inv;
        out_len = len_sq * inv;
    }
}

} // namespace

bool BowChildDeviceNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ad8u, 0x10487ad4u, 0x10027f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027f14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027f04u>>(type);
}

bool BowChildDeviceNormal::init_(sead::Heap* heap) { return true; }

void BowChildDeviceNormal::leave_() {}

void BowChildDeviceNormal::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mAccelRate_s, "AccelRate");
    getStaticParam(&mBrakeStartDist_s, "BrakeStartDist");
    getStaticParam(&mVibrationSpeed_s, "VibrationSpeed");
    getStaticParam(&mStopDist_s, "StopDist");
    getStaticParam(&mVibrationLength_s, "VibrationLength");
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mIsMoveAccel_s, "IsMoveAccel");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

void BowChildDeviceNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x84, static_cast<u32>(0u));
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x5c), detail::ptrOf(mActor));
    detail::writeField<f32>(this, 0x44, 0.0f);
    detail::writeField<f32>(this, 0x48, 0.0f);
    detail::writeField<f32>(this, 0x4c, -1.0f);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mWaitTime_s), 0x0);
    detail::writeField<u32>(this, 0x90, static_cast<u32>(1u));
    detail::writeField<f32>(this, 0x54, fval_1);
    detail::writeField<u32>(this, 0x8c, static_cast<u32>(0u));
    detail::writeField<f32>(this, 0x50, fval_1);
    detail::writeField<u8>(this, 0x88, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x58, -1.0f);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10027f8cu), 0u, 0u, 0u, -1.0f);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_2 == 0) {
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xf8);
        if (val_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x0348799cu, val_3);
        return;
    } else {
        botw::abi::call<void>(0x0348799cu, val_2);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xf8);
        if (val_4 == 0) {
            return;
        }
        botw::abi::call<void>(0x0348799cu, val_4);
        return;
    }
}

void BowChildDeviceNormal::calc_() {
    botw::abi::call<void>(kTurnCtrlInit, detail::fieldPtr(this, 0x5c), detail::ptrOf(mActor));

    botw::GuestLocal<sead::Vector3f> target_pos{};
    void* target_src = detail::ptrOf(mTargetPos_d);
    detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(target_src, 0x0));
    detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(target_src, 0x4));
    detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(target_src, 0x8));

    void* actor = detail::ptrOf(mActor);
    const f32 actor_x = detail::readField<f32>(actor, 0x204);
    const f32 actor_y = detail::readField<f32>(actor, 0x214);
    const f32 actor_z = detail::readField<f32>(actor, 0x224);

    const f32 zero = detail::readGlobal<f32>(0x10027f84u);
    const f32 neg_one = detail::readGlobal<f32>(0x10027f88u);
    const f32 eps = detail::readGlobal<f32>(0x10027fb4u);

    bool use_parent = (detail::readField<u32>(actor, 0xfc) != 0u);
    if (!use_parent) {
        void* flag_ptr = detail::readPtr(actor, 0x4fc);
        use_parent =
            (flag_ptr != nullptr && ((detail::readField<u32>(flag_ptr, 0x0) >> 17u) & 1u) != 0u);
    }

    if (use_parent) {
        void* parent =
            botw::abi::call<void*>(kResolveActorLink, detail::ptrOf(mParentActor_d), 0u, 0u);
        if (detail::readGlobal<u32>(kParentRttiInitFlag) == 0u) {
            detail::writeGlobal<u32>(kParentRttiInitFlag, 1u);
            detail::writeGlobal<u32>(kParentRttiType, kParentRttiStr);
        }
        if (parent == nullptr ||
            detail::vcallAt<u32>(parent, 0xe8, 0x0c, detail::globalPtr(kParentRttiType)) == 0u) {
            parent = nullptr;
        }
        if (detail::readGlobal<u32>(kParentSubRttiInitFlag) == 0u) {
            detail::writeGlobal<u32>(kParentSubRttiInitFlag, 1u);
            detail::writeGlobal<u32>(kParentSubRttiType, kParentSubRttiStr);
        }
        if (parent != nullptr &&
            detail::vcallAt<u32>(parent, 0xe8, 0x0c, detail::globalPtr(kParentSubRttiType)) != 0u &&
            detail::guestAddrOf(parent) + 0xf04u != 0u) {
            if (detail::readField<u8>(parent, 0xf89) != 0u) {
                f32 px = detail::readField<f32>(parent, 0x200);
                f32 py = detail::readField<f32>(parent, 0x210);
                f32 pz = detail::readField<f32>(parent, 0x220);
                const f32 len_sq = std::fmaf(pz, pz, std::fmaf(px, px, py * py));
                if (len_sq > 0.0f) {
                    const f32 inv = detail::invSqrt(len_sq);
                    px *= inv;
                    py *= inv;
                    pz *= inv;
                }
                writeVec3(target_pos.ptr(), px, py, pz);
            } else {
                writeVec3(target_pos.ptr(), actor_x, actor_y,
                          actor_z - detail::readGlobal<f32>(0x10027fa0u));
            }
        }
    }

    if (detail::readField<u32>(this, 0x90) == 1u) {
        botw::abi::call<void>(kGetTargetOffsetPos, this, target_pos.ptr(),
                              detail::readField<u32>(detail::ptrOf(mID_d), 0x0),
                              detail::readField<u32>(this, 0x84));
    }

    f32 dir_x = detail::readField<f32>(target_pos.ptr(), 0x0) - actor_x;
    f32 dir_y = detail::readField<f32>(target_pos.ptr(), 0x4) - actor_y;
    f32 dir_z = detail::readField<f32>(target_pos.ptr(), 0x8) - actor_z;
    f32 dir_len = 0.0f;
    normalizeDir(dir_x, dir_y, dir_z, dir_len);

    botw::GuestLocal<sead::Vector3f> euler{};
    botw::GuestLocal<detail::LocalStorage<0x24u>> rot_mtx{};
    writeVec3(euler.ptr(), zero, detail::readGlobal<f32>(0x10027fa4u), zero);
    botw::abi::call<void>(kMakeMtx33FromEuler, rot_mtx.ptr(), euler.ptr());

    f32 turn_x = 0.0f;
    f32 turn_y = 0.0f;
    f32 turn_z = 0.0f;
    mulMtx33Vec3(rot_mtx.ptr(), dir_x, dir_y, dir_z, turn_x, turn_y, turn_z);
    writeVec3(target_pos.ptr(), turn_x, turn_y, turn_z);
    botw::abi::call<void>(kTurnCtrlUpdate, detail::fieldPtr(this, 0x5c), target_pos.ptr(),
                          detail::readGlobal<f32>(0x10027fa8u),
                          detail::readGlobal<f32>(0x10027facu),
                          detail::readGlobal<f32>(0x10027fb0u));

    botw::GuestLocal<detail::LocalStorage<0x24u>> local_mtx{};
    detail::copyWords(local_mtx.ptr(), detail::fieldPtr(this, 0x5c), 9u);
    writeVec3(euler.ptr(), detail::readField<f32>(detail::ptrOf(mXRotateAngle_d), 0x0), zero, zero);
    botw::abi::call<void>(kMakeMtx33FromEuler, rot_mtx.ptr(), euler.ptr());
    mulMtx33InPlace(local_mtx.ptr(), rot_mtx.ptr());

    const u32 state = detail::readField<u32>(this, 0x90);
    if (state == 0u) {
        botw::abi::call<void>(kUpdateTimer, detail::fieldPtr(this, 0x44));
        botw::GuestLocal<sead::Vector3f> vib_pos{};
        botw::abi::call<void>(kGetTargetOffsetPos, this, vib_pos.ptr(),
                              detail::readField<u32>(detail::ptrOf(mID_d), 0x0),
                              detail::readField<u32>(this, 0x84));

        const u32 id = detail::readField<u32>(detail::ptrOf(mID_d), 0x0);
        const u32 slot = detail::readField<u32>(this, 0x84);
        const u32 table_idx = id * 5u + slot;
        const u32 entry_addr = kVibOffsetTableAddr + table_idx * 12u;
        const f32 phase_scale = detail::readField<f32>(this, 0x44) *
                                detail::readField<f32>(detail::ptrOf(mVibrationSpeed_s), 0x0);
        const f32 tx = detail::readGlobal<f32>(entry_addr + 0u);
        const f32 ty = detail::readGlobal<f32>(entry_addr + 4u);
        const f32 tz = detail::readGlobal<f32>(entry_addr + 8u);

        const f32 sx = botw::abi::call<f32>(kSinScalar, phase_scale * tx);
        const f32 vx = std::fmaf(sx, detail::readField<f32>(detail::ptrOf(mVibrationLength_s), 0x0),
                                 detail::readField<f32>(vib_pos.ptr(), 0x0));
        const f32 sy = botw::abi::call<f32>(kSinScalar, phase_scale * ty);
        const f32 vy = std::fmaf(sy, detail::readField<f32>(detail::ptrOf(mVibrationLength_s), 0x0),
                                 detail::readField<f32>(vib_pos.ptr(), 0x4));
        const f32 sz = botw::abi::call<f32>(kSinScalar, phase_scale * tz);
        const f32 vz = std::fmaf(sz, detail::readField<f32>(detail::ptrOf(mVibrationLength_s), 0x0),
                                 detail::readField<f32>(vib_pos.ptr(), 0x8));

        f32 dx = vx - actor_x;
        f32 dy = vy - actor_y;
        f32 dz = vz - actor_z;
        f32 dist = 0.0f;
        normalizeDir(dx, dy, dz, dist);

        const f32 stop_dist = detail::readField<f32>(detail::ptrOf(mStopDist_s), 0x0);
        f32 step = dist;
        if (!(dist < stop_dist)) {
            const f32 cur_speed = detail::readField<f32>(this, 0x80);
            step = (stop_dist - cur_speed >= 0.0f) ? cur_speed : stop_dist;
        }

        void* actor_cur = detail::ptrOf(mActor);
        void* phys = detail::readPtr(actor_cur, 0xf4);
        if (phys != nullptr) {
            botw::GuestLocal<detail::LocalStorage<0x30u>> out_mtx{};
            writeMtx34From33AndPos(out_mtx.ptr(), local_mtx.ptr(), actor_x + dx * step,
                                   actor_y + dy * step, actor_z + dz * step);
            botw::abi::call<void>(kApplyPhysMtx, phys, out_mtx.ptr(), eps);
        }

        detail::writeField<f32>(
            this, 0x80, detail::readField<f32>(this, 0x80) * detail::readGlobal<f32>(0x10027fb8u));
        if (!(detail::readField<f32>(this, 0x44) > eps)) {
            const f32 move_time = detail::readField<f32>(detail::ptrOf(mMoveTime_s), 0x0);
            u32 next_slot = detail::readField<u32>(this, 0x84) + 1u;
            if (next_slot >= 5u)
                next_slot = 0u;
            detail::writeField<f32>(this, 0x50, move_time);
            detail::writeField<f32>(this, 0x54, move_time);
            detail::writeField<f32>(this, 0x58, neg_one);
            detail::writeField<f32>(this, 0x80, zero);
            detail::writeField<u32>(this, 0x84, next_slot);
            detail::writeField<u32>(this, 0x90, 1u);
        }
        return;
    }

    botw::abi::call<void>(kUpdateTimer, detail::fieldPtr(this, 0x50));
    if (!(detail::readField<f32>(this, 0x50) > eps)) {
        if (state == 1u) {
            const f32 move_time = detail::readField<f32>(detail::ptrOf(mMoveTime_s), 0x0);
            detail::writeField<f32>(this, 0x58, neg_one);
            detail::writeField<f32>(this, 0x54, move_time);
            detail::writeField<u32>(this, 0x90, 2u);
            detail::writeField<f32>(this, 0x50, move_time);
            return;
        }
        if (state == 2u) {
            const f32 move_time = detail::readField<f32>(detail::ptrOf(mMoveTime_s), 0x0);
            detail::writeField<f32>(this, 0x4c, neg_one);
            detail::writeField<f32>(this, 0x48, move_time);
            detail::writeField<u32>(this, 0x90, 0u);
            detail::writeField<f32>(this, 0x44, move_time);
            return;
        }
    }

    if (detail::readField<u8>(this, 0x88) == 0u &&
        botw::abi::call<u32>(kCheckActorFlag2c1b5c4, detail::ptrOf(mActor), 0u) != 0u) {
        u32 stuck_cnt = detail::readField<u32>(this, 0x8c) + 1u;
        detail::writeField<u32>(this, 0x8c, stuck_cnt);
        if (static_cast<s32>(stuck_cnt) > 120) {
            setFailed();
            stuck_cnt = detail::readField<u32>(this, 0x8c);
        }
        if (static_cast<s32>(stuck_cnt) > 30) {
            detail::writeField<u8>(this, 0x88, 1u);
        }
    } else {
        detail::writeField<u32>(this, 0x8c, 0u);
    }

    const u32 cur_state = detail::readField<u32>(this, 0x90);
    if (cur_state == 1u) {
        if (detail::readField<u8>(detail::ptrOf(mIsMoveAccel_s), 0x0) != 0u) {
            const f32 accel_rate = detail::readField<f32>(detail::ptrOf(mAccelRate_s), 0x0);
            const f32 dt = detail::getWorldDelta(botw::abi::call<u32>(kGetCurrentCoreId));
            const f32 target_speed = detail::readField<f32>(detail::ptrOf(mMoveSpeed_s), 0x0);
            botw::abi::call<void>(kChaseFloat, detail::fieldPtr(this, 0x80), target_speed,
                                  accel_rate * dt);
        } else {
            detail::writeField<f32>(this, 0x80,
                                    detail::readField<f32>(detail::ptrOf(mMoveSpeed_s), 0x0));
        }
    } else {
        detail::writeField<f32>(
            this, 0x80, detail::readField<f32>(this, 0x80) * detail::readGlobal<f32>(0x10027fbcu));
    }

    botw::GuestLocal<sead::Vector3f> move_target{};
    botw::abi::call<void>(kGetTargetOffsetPos, this, move_target.ptr(),
                          detail::readField<u32>(detail::ptrOf(mID_d), 0x0),
                          detail::readField<u32>(this, 0x84));

    f32 dx = detail::readField<f32>(move_target.ptr(), 0x0) - actor_x;
    f32 dy = detail::readField<f32>(move_target.ptr(), 0x4) - actor_y;
    f32 dz = detail::readField<f32>(move_target.ptr(), 0x8) - actor_z;
    f32 dist = 0.0f;
    normalizeDir(dx, dy, dz, dist);

    bool arrived = false;
    if (detail::readField<u32>(this, 0x90) == 2u) {
        if (dist < detail::readField<f32>(detail::ptrOf(mStopDist_s), 0x0)) {
            const f32 wait_time = detail::readField<f32>(detail::ptrOf(mWaitTime_s), 0x0);
            detail::writeField<f32>(this, 0x4c, neg_one);
            detail::writeField<f32>(this, 0x44, wait_time);
            detail::writeField<f32>(this, 0x48, wait_time);
            detail::writeField<u32>(this, 0x90, 0u);
            arrived = true;
            detail::writeField<u8>(this, 0x88, 0u);
        }
    } else if (dist < detail::readField<f32>(detail::ptrOf(mBrakeStartDist_s), 0x0)) {
        detail::writeField<u32>(this, 0x90, 2u);
    }

    const f32 dt = detail::getWorldDelta(botw::abi::call<u32>(kGetCurrentCoreId));
    f32 step = detail::readField<f32>(this, 0x80) * dt;
    if (arrived) {
        step = zero;
    } else if (step > dist) {
        step = dist;
    }

    void* actor_cur = detail::ptrOf(mActor);
    void* phys = detail::readPtr(actor_cur, 0xf4);
    if (phys != nullptr) {
        botw::GuestLocal<detail::LocalStorage<0x30u>> out_mtx{};
        writeMtx34From33AndPos(out_mtx.ptr(), local_mtx.ptr(), actor_x + dx * step,
                               actor_y + dy * step, actor_z + dz * step);
        botw::abi::call<void>(kApplyPhysMtx, phys, out_mtx.ptr(), eps);
    }
}

BOTW_EXPORT(0x02129564, &BowChildDeviceNormal::enter_);
BOTW_EXPORT(0x02129950, &BowChildDeviceNormal::calc_);
BOTW_EXPORT(0x0212ba08, &BowChildDeviceNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02129508, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212955c, &BowChildDeviceNormal::init_);
BOTW_EXPORT(0x0212a5c8, &BowChildDeviceNormal::leave_);
BOTW_EXPORT(0x0212a5cc, &BowChildDeviceNormal::loadParams_);

} // namespace uking::action
