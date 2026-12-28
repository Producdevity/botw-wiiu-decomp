// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonMoveTo.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct Matrix34F {
    be<f32> m[12];
};
BOTW_CHECK_SIZE(Matrix34F, 0x30);

struct Matrix34Array18 {
    Matrix34F items[18];
};

constexpr u32 kVfrMgrPtrAddr = 0x1047c258u;
constexpr u32 kVfrIndexTableAddr = 0x1054aba0u;
constexpr u32 kIdentityMtxAddr = 0x10549864u;
constexpr u32 kVecZeroAddr = 0x10549dd0u;
constexpr u32 kVecEyAddr = 0x10549de8u;
constexpr u32 kDragonRttiGuardAddr = 0x104867c4u;
constexpr u32 kDragonRttiTypeAddr = 0x104867c0u;
constexpr u32 kDragonRttiNameAddr = 0x10034560u;
constexpr u32 kBoneMtxCtorAddr = 0x0216e304u;
constexpr u32 kBoneSampleCount = 18u;

constexpr u32 kDragonFlagActive = 0x40000000u;
constexpr u32 kDragonFlagDisabled = 0x10000000u;

constexpr f32 kNormSqDiffLimit = 0.1f;
constexpr f32 kAltTargetHeightLimit = 30.0f;
constexpr f32 kSmallRollTargetLimit = 0.1f;
constexpr f32 kUpDriftScale = 0.05f;

void copyVec3Raw(sead::Vector3f& dst, const sead::Vector3f& src) {
    std::memcpy(&dst.x, &src.x, sizeof(f32));
    std::memcpy(&dst.y, &src.y, sizeof(f32));
    std::memcpy(&dst.z, &src.z, sizeof(f32));
}

sead::Vector3f actorPosOf(const void* actor) {
    sead::Vector3f pos;
    pos.x = detail::readField<f32>(actor, 0x204u);
    pos.y = detail::readField<f32>(actor, 0x214u);
    pos.z = detail::readField<f32>(actor, 0x224u);
    return pos;
}

template <typename T> T* readPtrField(const void* obj, u32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = detail::readField<u32>(obj, offset);
    return botw::guest_to_host<T>(raw);
#else
    T* out = nullptr;
    std::memcpy(&out, static_cast<const u8*>(obj) + offset, sizeof(out));
    return out;
#endif
}

f32 readVfrDeltaTime() {
    void* vfr_mgr = detail::ptrOf(botw::global_at<gptr<void>, kVfrMgrPtrAddr>());
    const s32 slot = botw::abi::call<s32>(0x020077c4u);
    const auto* table = botw::global_ptr_at<be<u32>, kVfrIndexTableAddr>();
    const u32 idx = static_cast<u32>(table[slot]);
    const u32 field_off = (idx < 3u) ? (0xc0u + idx * 4u) : 0xc0u;
    void* dt_ptr = readPtrField<void>(vfr_mgr, field_off);
    return detail::readField<f32>(dt_ptr, 0x0u);
}

void* dragonRttiType() {
    auto& guard = botw::global_at<be<u32>, kDragonRttiGuardAddr>();
    auto& type_ptr = botw::global_at<be<u32>, kDragonRttiTypeAddr>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        type_ptr = kDragonRttiNameAddr;
    }
    return &type_ptr;
}

void* queryDragonActor(void* actor) {
    void* type = dragonRttiType();
    if (!actor)
        return nullptr;
    return detail::vcallAt<bool>(actor, 0xe8u, 0x0cu, type) ? actor : nullptr;
}

void fetchBoneMatrix(const void* actor, const void* bone_entry, Matrix34F* out_mtx) {
    const s32 list_idx = static_cast<s32>(detail::readField<s16>(bone_entry, 0x0u));
    const s32 bone_idx = static_cast<s32>(detail::readField<s16>(bone_entry, 0x2u));
    void* model_mgr = readPtrField<void>(actor, 0x330u);
    const u32 count = detail::readField<u32>(model_mgr, 0x1cu);
    void* holder = nullptr;
    if (static_cast<u32>(list_idx) < count) {
        const u8* arr = readPtrField<const u8>(model_mgr, 0x24u);
        holder = readPtrField<void>(arr, static_cast<u32>(list_idx) * 4u);
    }
    void* model = readPtrField<void>(holder, 0x0u);
    detail::vcallAt<void>(model, 0x74u, 0x74u, out_mtx, bone_idx);
}

} // namespace

DragonMoveTo* DragonMoveTo::construct(DragonMoveTo* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<DragonMoveTo*>(detail::allocObject(0xd4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
#if BOTW_GUEST_LAYOUT
    detail::writeGuestPtr(self, 0xc, 0x10034750u);
    self->mRollMax_s = nullptr;
    self->mRollSpeed_s = nullptr;
    self->mRollMaxSpeed_s = nullptr;
    self->mRollAmount_s = nullptr;
    self->mRestoreUp_s = nullptr;
    self->mBackAdjustAngle_s = nullptr;
    self->mBackAdjustRestoreUp_s = nullptr;
    self->mFixAngle_s = nullptr;
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    self->mFrontDir_d = nullptr;
    self->mTargetPos_d = nullptr;
    botw::abi::call<void>(0x0200c00cu, self->mTargetItems, 3u, 0x18u, 0x0216e660u);
    self->mSub88Count = 0;
    self->mSub88Buffer = nullptr;
    const auto* ident = botw::global_ptr_at<Matrix34F, kIdentityMtxAddr>();
    for (u32 i = 0; i < 12u; ++i)
        self->mMtx[i] = ident->m[i];
    self->mUp = botw::global_at<sead::Vector3f, kVecEyAddr>();
    const f32 init_f = static_cast<f32>(botw::global_at<be<f32>, 0x100344ecu>());
    self->mRollAngle = init_f;
    self->mFloatD0 = init_f;
#endif
    return self;
}

void DragonMoveTo::destroy(DragonMoveTo* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    detail::writeGuestPtr(self, 0xc, 0x10034750u);
    if (u8* buf = detail::ptrOf(self->mSub88Buffer)) {
        s32 count = static_cast<s32>(self->mSub88Count);
        for (s32 i = 0; i < count; ++i) {
            u8* elem = buf + static_cast<u32>(i) * 0x20u;
            detail::vcallSlot<void>(elem, 0x1c, 0u, 2u);
            count = static_cast<s32>(self->mSub88Count);
            buf = detail::ptrOf(self->mSub88Buffer);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u,
                                            detail::ptrOf(botw::global_at<gptr<u8>, 0x1046c8b0u>()),
                                            detail::ptrOf(self->mSub88Buffer));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::ptrOf(self->mSub88Buffer));
        self->mSub88Count = 0;
        self->mSub88Buffer = nullptr;
    }
#endif
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool DragonMoveTo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fc8u, 0x10487fc4u, 0x10034510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100344f0u>>(type);
}

void DragonMoveTo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::vcallAt<void>(detail::addOffset(this, 0x30), 0x04, 0x1c);
    const u32 init_f_bits = detail::readGlobal<u32>(0x10034570u);
    const f32 init_f = detail::bitsToFloat(init_f_bits);
    botw::abi::call<void>(0x037946f0u, this, detail::readPtr(this, 0x30), 1u, 0u, 0u, init_f);
    if (detail::readGlobal<u32>(0x104867c4u) == 0u) {
        detail::writeGlobal<u32>(0x104867c4u, 1u);
        detail::writeGlobal<u32>(0x104867c0u, 0x10034560u);
    }
    void* actor = detail::ptrOf(mActor);
    if (!actor || detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867c0u)) == 0u) {
        return;
    }
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(&mTargetItems[i], 0x10, init_f_bits);
        detail::writeField<u8>(&mTargetItems[i], 0x14, 0u);
    }
    void* mtx = botw::abi::call<void*>(0x0200fa54u, actor);
    botw::abi::call<void>(0x03c6fe5cu, mtx, mMtx);
    void* mtx2 = botw::abi::call<void*>(0x0200fa54u, actor);
    detail::writeField<u32>(this, 0xc0, detail::readField<u32>(mtx2, 0x04));
    detail::writeField<u32>(this, 0xc4, detail::readField<u32>(mtx2, 0x14));
    detail::writeField<u32>(this, 0xc8, detail::readField<u32>(mtx2, 0x24));
    if (botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor)) != 0u)
        mFlags.set(Flag_Changeable);
}

void DragonMoveTo::leave_() {
    for (s32 i = 0; i < 3; ++i)
        botw::abi::call<void>(0x0383f67cu, &mTargetItems[i]);
}

void DragonMoveTo::loadParams_() {
    getStaticParam(&mRollMax_s, "RollMax");
    getStaticParam(&mRollSpeed_s, "RollSpeed");
    getStaticParam(&mRollMaxSpeed_s, "RollMaxSpeed");
    getStaticParam(&mRollAmount_s, "RollAmount");
    getStaticParam(&mRestoreUp_s, "RestoreUp");
    getStaticParam(&mBackAdjustAngle_s, "BackAdjustAngle");
    getStaticParam(&mBackAdjustRestoreUp_s, "BackAdjustRestoreUp");
    getStaticParam(&mFixAngle_s, "FixAngle");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mFrontDir_d, "FrontDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void DragonMoveTo::updateUpVector_(const void* dragon, const sead::Vector3f& dragon_pos,
                                   const sead::Vector3f& horz_dir, f32 horz_len, f32 dt) {
    const auto& ey = botw::global_at<sead::Vector3f, kVecEyAddr>();
    sead::Vector3f desired_up;
    desired_up.x = static_cast<f32>(ey.x) + static_cast<f32>(horz_dir.x);
    desired_up.y = static_cast<f32>(ey.y) + static_cast<f32>(horz_dir.y);
    desired_up.z = static_cast<f32>(ey.z) + static_cast<f32>(horz_dir.z);

    const f32 back_adj_angle = static_cast<f32>(*detail::ptrOf(mBackAdjustAngle_s));
    f32 restore_up = static_cast<f32>(*detail::ptrOf(mRestoreUp_s));
    bool use_alt_target = false;
    if (!(back_adj_angle < 0.0f)) {
        const f32 cos_limit = botw::abi::call<f32>(0x0205495cu, back_adj_angle);
        if (horz_len < cos_limit &&
            detail::readField<f32>(dragon, 0x1800u) > kAltTargetHeightLimit) {
            use_alt_target = true;
        }
    }

    if (use_alt_target) {
        const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        desired_up.x = static_cast<f32>(target_pos->x) - static_cast<f32>(dragon_pos.x);
        desired_up.y = static_cast<f32>(target_pos->y) - static_cast<f32>(dragon_pos.y);
        desired_up.z = static_cast<f32>(target_pos->z) - static_cast<f32>(dragon_pos.z);
        restore_up = static_cast<f32>(*detail::ptrOf(mBackAdjustRestoreUp_s));
    }

    const f32 dx = desired_up.x;
    const f32 dy = desired_up.y;
    const f32 dz = desired_up.z;
    const f32 dsq = std::fma(dz, dz, std::fma(dx, dx, dy * dy));
    if (dsq > 0.0f) {
        const f32 inv = detail::invSqrt(dsq);
        desired_up.x = dx * inv;
        desired_up.y = dy * inv;
        desired_up.z = dz * inv;
    }

    mUp.x = static_cast<f32>(mUp.x) +
            ((static_cast<f32>(desired_up.x) - static_cast<f32>(mUp.x)) * restore_up) * dt;
    mUp.y = static_cast<f32>(mUp.y) +
            ((static_cast<f32>(desired_up.y) - static_cast<f32>(mUp.y)) * restore_up) * dt;
    mUp.z = static_cast<f32>(mUp.z) +
            ((static_cast<f32>(desired_up.z) - static_cast<f32>(mUp.z)) * restore_up) * dt;

    const f32 ux = mUp.x;
    const f32 uy = mUp.y;
    const f32 uz = mUp.z;
    const f32 usq = std::fma(uz, uz, std::fma(ux, ux, uy * uy));
    if (usq > 0.0f) {
        const f32 inv = detail::invSqrt(usq);
        mUp.x = ux * inv;
        mUp.y = uy * inv;
        mUp.z = uz * inv;
    }
}

void DragonMoveTo::updateRollAndMatrix_(const sead::Vector3f& move_dir, f32 roll_target,
                                        bool is_fixed) {
    if (!is_fixed) {
        const f32 roll_speed = static_cast<f32>(*detail::ptrOf(mRollSpeed_s));
        const f32 max_speed = static_cast<f32>(*detail::ptrOf(mRollMaxSpeed_s));
        f32 roll_vel = (roll_target - static_cast<f32>(mRollAngle)) * roll_speed;
        if (roll_vel < -max_speed)
            roll_vel = -max_speed;
        else if (roll_vel > max_speed)
            roll_vel = max_speed;

        const f32 raw_dt = readVfrDeltaTime();
        f32 next_roll = std::fma(roll_vel, raw_dt, static_cast<f32>(mRollAngle));
        const f32 roll_max = static_cast<f32>(*detail::ptrOf(mRollMax_s));
        if (next_roll < -roll_max)
            next_roll = -roll_max;
        else if (next_roll > roll_max)
            next_roll = roll_max;
        mRollAngle = next_roll;
    }

    const f32 roll_max = static_cast<f32>(*detail::ptrOf(mRollMax_s));
    const f32 norm_t = (static_cast<f32>(mRollAngle) + roll_max) / (roll_max + roll_max);
    const f32 eased = botw::abi::call<f32>(0x0216c774u, norm_t);
    const f32 neg_max = -roll_max;
    const f32 angle = std::fma(roll_max - neg_max, eased, neg_max);

    botw::GuestLocal<Matrix34F> rot_mtx;
    const auto* ident = botw::global_ptr_at<Matrix34F, kIdentityMtxAddr>();
    for (u32 i = 0; i < 12u; ++i)
        rot_mtx->m[i] = ident->m[i];

    botw::GuestLocal<sead::Vector3f> front_col;
    front_col->x = static_cast<f32>(mMtx[2]);
    front_col->y = static_cast<f32>(mMtx[6]);
    front_col->z = static_cast<f32>(mMtx[10]);
    botw::abi::call<void>(0x02017804u, rot_mtx.ptr(), front_col.ptr(), angle);

    botw::GuestLocal<sead::Vector3f> rotated_up;
    botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), &mUp, rotated_up.ptr());

    botw::GuestLocal<sead::Vector3f> dir_arg(move_dir);
    botw::abi::call<void>(0x037d045cu, mMtx, dir_arg.ptr(), rotated_up.ptr(),
                          botw::global_ptr_at<sead::Vector3f, kVecZeroAddr>(), 0u);
}

void DragonMoveTo::updateBoneTargets_(const void* dragon) {
    const u32 flags = detail::readField<u32>(dragon, 0x1804u);
    if ((flags & kDragonFlagActive) == 0u || (flags & kDragonFlagDisabled) != 0u)
        return;

    if (!(detail::vcallAt<f32>(dragon, 0xe8u, 0x45cu) > 0.0f))
        return;

    void* actor = detail::ptrOf(mActor);
    u8* bone_buf = detail::ptrOf(mSub88Buffer);
    if (static_cast<f32>(mTargetItems[0].mTimer) < 0.0f) {
        botw::GuestLocal<Matrix34F> head_mtx;
        fetchBoneMatrix(actor, bone_buf, head_mtx.ptr());
        botw::GuestLocal<sead::Vector3f> head_pos;
        head_pos->x = static_cast<f32>(head_mtx->m[3]);
        head_pos->y = static_cast<f32>(head_mtx->m[7]);
        head_pos->z = static_cast<f32>(head_mtx->m[11]);
        botw::abi::call<u32>(0x0216cc44u, this, 0u, head_pos.ptr());
    }

    if (static_cast<f32>(mTargetItems[1].mTimer) < 0.0f ||
        static_cast<f32>(mTargetItems[2].mTimer) < 0.0f) {
        botw::GuestLocal<Matrix34Array18> bone_mtxs;
        botw::abi::call<void>(0x0200c00cu, bone_mtxs.ptr(), kBoneSampleCount,
                              static_cast<u32>(sizeof(Matrix34F)), kBoneMtxCtorAddr);
        const u32 sub_count = static_cast<u32>(static_cast<s32>(mSub88Count));
        for (u32 i = 0; i < kBoneSampleCount; ++i) {
            const u8* entry = (i < sub_count) ? (bone_buf + i * 0x20u) : bone_buf;
            Matrix34F* dst = (i < kBoneSampleCount) ? &bone_mtxs->items[i] : &bone_mtxs->items[0];
            fetchBoneMatrix(actor, entry, dst);
        }

        s32 found_idx = 0;
        if (static_cast<f32>(mTargetItems[1].mTimer) < 0.0f) {
            bool matched = false;
            for (s32 i = 0; i < static_cast<s32>(kBoneSampleCount); ++i) {
                botw::GuestLocal<sead::Vector3f> pos;
                pos->x = static_cast<f32>(bone_mtxs->items[static_cast<u32>(i)].m[3]);
                pos->y = static_cast<f32>(bone_mtxs->items[static_cast<u32>(i)].m[7]);
                pos->z = static_cast<f32>(bone_mtxs->items[static_cast<u32>(i)].m[11]);
                if (botw::abi::call<u32>(0x0216cc44u, this, 1u, pos.ptr()) != 0u) {
                    found_idx = i;
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                botw::abi::call<void>(0x0383f67cu, &mTargetItems[1]);
                mTargetItems[1].mFlag = 0u;
            }
        }

        if (static_cast<f32>(mTargetItems[2].mTimer) < 0.0f) {
            bool matched = false;
            for (s32 i = static_cast<s32>(kBoneSampleCount) - 1; i > found_idx; --i) {
                botw::GuestLocal<sead::Vector3f> pos;
                pos->x = static_cast<f32>(bone_mtxs->items[static_cast<u32>(i)].m[3]);
                pos->y = static_cast<f32>(bone_mtxs->items[static_cast<u32>(i)].m[7]);
                pos->z = static_cast<f32>(bone_mtxs->items[static_cast<u32>(i)].m[11]);
                if (botw::abi::call<u32>(0x0216cc44u, this, 2u, pos.ptr()) != 0u) {
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                botw::abi::call<void>(0x0383f67cu, &mTargetItems[2]);
                mTargetItems[2].mFlag = 0u;
            }
        }
    }

    for (u32 i = 0; i < 3u; ++i) {
        if (!(static_cast<f32>(mTargetItems[i].mTimer) < 0.0f))
            botw::abi::call<void>(0x0379241cu, &mTargetItems[i].mTimer, -1.0f);
    }
}

void DragonMoveTo::calc_() {
    const f32 raw_dt = readVfrDeltaTime();
    const f32 dt = (raw_dt - 1.0f >= 0.0f) ? 1.0f : raw_dt;

    void* actor = detail::ptrOf(mActor);
    void* dragon = queryDragonActor(actor);
    if (!dragon)
        return;

    if (botw::abi::call<u32>(0x037966a8u, actor) != 0u) {
        const auto* front_d = detail::ptrOf(mFrontDir_d);
        sead::Vector3f move_dir;
        move_dir.x = static_cast<f32>(front_d->x) * -1.0f;
        move_dir.y = static_cast<f32>(front_d->y) * -1.0f;
        move_dir.z = -static_cast<f32>(front_d->z);
        const f32 dir_sq =
            std::fma(static_cast<f32>(move_dir.z), static_cast<f32>(move_dir.z),
                     std::fma(static_cast<f32>(move_dir.x), static_cast<f32>(move_dir.x),
                              static_cast<f32>(move_dir.y) * static_cast<f32>(move_dir.y)));
        if (std::fabs(dir_sq - 1.0f) > kNormSqDiffLimit && dir_sq > 0.0f) {
            const f32 inv = detail::invSqrt(dir_sq);
            move_dir.x = static_cast<f32>(move_dir.x) * inv;
            move_dir.y = static_cast<f32>(move_dir.y) * inv;
            move_dir.z = static_cast<f32>(move_dir.z) * inv;
        }

        sead::Vector3f target_pos;
        copyVec3Raw(target_pos, *detail::ptrOf(mTargetPos_d));
        if (std::isnan(static_cast<f32>(target_pos.x)) ||
            std::isnan(static_cast<f32>(target_pos.y)) ||
            std::isnan(static_cast<f32>(target_pos.z))) {
            target_pos = actorPosOf(actor);
        }

        const sead::Vector3f dragon_pos = actorPosOf(dragon);
        f32 dx = static_cast<f32>(dragon_pos.x) - static_cast<f32>(target_pos.x);
        f32 dy = static_cast<f32>(dragon_pos.y) - static_cast<f32>(target_pos.y);
        f32 dz = static_cast<f32>(dragon_pos.z) - static_cast<f32>(target_pos.z);
        const f32 dsq = std::fma(dy, dy, dx * dx) + dz * dz;
        if (dsq > 0.0f) {
            const f32 inv = detail::invSqrt(dsq);
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
        const f32 horz_sq = (dx * dx) + (dz * dz);
        const f32 horz_len =
            (horz_sq > 0.0f) ? (detail::invSqrt(horz_sq) * horz_sq) : (0.0f * horz_sq);

        bool is_fixed = false;
        const f32 fix_angle = static_cast<f32>(*detail::ptrOf(mFixAngle_s));
        if (!(fix_angle < 0.0f)) {
            const f32 cos_limit = botw::abi::call<f32>(0x0205495cu, fix_angle);
            if (horz_len < cos_limit)
                is_fixed = true;
        }

        if (!is_fixed) {
            sead::Vector3f horz_dir;
            horz_dir.x = move_dir.x;
            horz_dir.y = 0.0f;
            horz_dir.z = move_dir.z;
            const f32 hsq = std::fma(static_cast<f32>(horz_dir.x), static_cast<f32>(horz_dir.x),
                                     static_cast<f32>(horz_dir.z) * static_cast<f32>(horz_dir.z));
            if (hsq > 0.0f) {
                const f32 inv = detail::invSqrt(hsq);
                horz_dir.x = static_cast<f32>(horz_dir.x) * inv;
                horz_dir.z = static_cast<f32>(horz_dir.z) * inv;
            }
            updateUpVector_(dragon, dragon_pos, horz_dir, horz_len, dt);
        }

        const f32 rx = static_cast<f32>(mMtx[0]);
        const f32 ry = static_cast<f32>(mMtx[4]);
        const f32 rz = static_cast<f32>(mMtx[8]);
        const f32 vx = detail::readField<f32>(dragon, 0x25cu);
        const f32 vy = detail::readField<f32>(dragon, 0x260u);
        const f32 vz = detail::readField<f32>(dragon, 0x264u);
        const f32 dot_rv = std::fma(vz, rz, (vx * rx) + (vy * ry));
        const f32 roll_target = -(dot_rv * static_cast<f32>(*detail::ptrOf(mRollAmount_s)));

        updateRollAndMatrix_(move_dir, roll_target, is_fixed);

        if (!is_fixed && std::fabs(roll_target) < kSmallRollTargetLimit) {
            const auto& ey = botw::global_at<sead::Vector3f, kVecEyAddr>();
            mUp.x = static_cast<f32>(mUp.x) + (static_cast<f32>(ey.x) * kUpDriftScale) * dt;
            mUp.y = static_cast<f32>(mUp.y) + (static_cast<f32>(ey.y) * kUpDriftScale) * dt;
            mUp.z = static_cast<f32>(mUp.z) + (static_cast<f32>(ey.z) * kUpDriftScale) * dt;
        }

        const sead::Vector3f self_pos = actorPosOf(actor);
        const f32 ox = static_cast<f32>(target_pos.x) - static_cast<f32>(self_pos.x);
        const f32 oy = static_cast<f32>(target_pos.y) - static_cast<f32>(self_pos.y);
        const f32 oz = static_cast<f32>(target_pos.z) - static_cast<f32>(self_pos.z);
        mMtx[3] = static_cast<f32>(self_pos.x) + ox;
        mMtx[7] = static_cast<f32>(self_pos.y) + oy;
        mMtx[11] = static_cast<f32>(self_pos.z) + oz;
        botw::abi::call<void>(0x0200fc80u, dragon, mMtx);
    }

    updateBoneTargets_(dragon);
}

BOTW_EXPORT(0x0216c24c, &DragonMoveTo::construct);
BOTW_EXPORT(0x0216c3c8, &DragonMoveTo::destroy);
BOTW_EXPORT(0x0216c5d0, &DragonMoveTo::enter_);
BOTW_EXPORT(0x0216cd24, &DragonMoveTo::calc_);
BOTW_EXPORT(0x0216e5a4, &DragonMoveTo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0216db7c, &DragonMoveTo::leave_);
BOTW_EXPORT(0x0216dbe4, &DragonMoveTo::loadParams_);

} // namespace uking::action
