// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantDoubleGroundPunch.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

#include <array>
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

constexpr u32 kPunchSafeStringVtable = 0x10263910u;

struct PunchSafeString {
    be<u32> cstr{};
    be<u32> vtbl{};
};
BOTW_CHECK_SIZE(PunchSafeString, 0x08);

struct PunchAnimKey {
    be<u32> cstr{};
    be<u32> vtbl{};
    be<f32> remain{};
    be<u32> extra{};
};
BOTW_CHECK_SIZE(PunchAnimKey, 0x10);

struct PunchActorRef {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(PunchActorRef, 0x0c);

struct PunchLinkData {
    gptr<void> mgr{};
    be<s32> handleId{};
    be<u8> handleFlag{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(PunchLinkData, 0x0c);

struct PunchVec3Bits {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(PunchVec3Bits, 0x0c);

u32 punchNegF32Bits(u32 bits) { return bits ^ 0x80000000u; }

f32 punchInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void punchNormalizeUp(const PunchVec3Bits& gravity, PunchVec3Bits& out_up, f32 zero, f32 half,
                      f32 three, f32 eps) {
    u32 out_x = punchNegF32Bits(static_cast<u32>(gravity.x));
    u32 out_y = punchNegF32Bits(static_cast<u32>(gravity.y));
    u32 out_z = punchNegF32Bits(static_cast<u32>(gravity.z));
    const f32 ux = std::bit_cast<f32>(out_x);
    const f32 uy = std::bit_cast<f32>(out_y);
    const f32 uz = std::bit_cast<f32>(out_z);
    const f32 sq = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
    f32 len = sq;
    if (sq > zero) {
        const f32 inv = punchInvSqrt(sq, half, three);
        out_x = std::bit_cast<u32>(ux * inv);
        out_y = std::bit_cast<u32>(uy * inv);
        out_z = std::bit_cast<u32>(uz * inv);
        len = sq * inv;
    }
    if (len < eps) {
        out_up.x = detail::readGlobal<u32>(0x10549de8u);
        out_up.y = detail::readGlobal<u32>(0x10549decu);
        out_up.z = detail::readGlobal<u32>(0x10549df0u);
    } else {
        out_up.x = out_x;
        out_up.y = out_y;
        out_up.z = out_z;
    }
}

void punchRotateVecByQuat(const std::array<be<f32>, 4>& quat, PunchVec3Bits& vec) {
    const f32 qx = static_cast<f32>(quat[0]);
    const f32 qy = static_cast<f32>(quat[1]);
    const f32 qz = static_cast<f32>(quat[2]);
    const f32 qw = static_cast<f32>(quat[3]);
    const f32 vx = std::bit_cast<f32>(static_cast<u32>(vec.x));
    const f32 vy = std::bit_cast<f32>(static_cast<u32>(vec.y));
    const f32 vz = std::bit_cast<f32>(static_cast<u32>(vec.z));

    const f32 qz_vy = qz * vy;
    const f32 qx_vx = qx * vx;
    const f32 qx_vz = qx * vz;
    const f32 qy_vx = qy * vx;

    const f32 s_y = std::fmaf(qz, vx, -qx_vz);
    const f32 s_z = std::fmaf(qx, vy, -qy_vx);
    const f32 s_x = std::fmaf(qy, vz, -qz_vy);

    const f32 tz = std::fmaf(qw, vz, s_z);
    const f32 ty = std::fmaf(qw, vy, s_y);
    const f32 tx = std::fmaf(qw, vx, s_x);

    const f32 ty_qz = ty * qz;
    const f32 w_tmp = std::fmaf(-qy, vy, -qx_vx);
    const f32 tx_qw_m = std::fmaf(tx, qw, -ty_qz);
    const f32 tx_qy = tx * qy;
    const f32 tw = std::fmaf(-qz, vz, w_tmp);
    const f32 x_tmp = std::fmaf(tz, qy, tx_qw_m);
    const f32 ty_qw = ty * qw;
    const f32 rx = std::fmaf(-tw, qx, x_tmp);
    const f32 z_tmp1 = std::fmaf(tx, qz, ty_qw);
    const f32 y_tmp1 = std::fmaf(ty, qx, -tx_qy);
    const f32 y_tmp2 = std::fmaf(-tz, qx, z_tmp1);
    const f32 z_tmp2 = std::fmaf(tz, qw, y_tmp1);
    const f32 ry = std::fmaf(-tw, qy, y_tmp2);
    const f32 rz = std::fmaf(-tw, qz, z_tmp2);

    vec.x = std::bit_cast<u32>(rx);
    vec.y = std::bit_cast<u32>(ry);
    vec.z = std::bit_cast<u32>(rz);
}

struct GiantSub424View {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[0x04]{};
};
BOTW_CHECK_OFFSET(GiantSub424View, mSub08, 0x08);

struct PrintFormatterBuf {
    u8 mData[0x20]{};
};
BOTW_CHECK_SIZE(PrintFormatterBuf, 0x20);

struct PrintFormatterView {
    BOTW_PAD(0x00, 0x04);
    gptr<void> mOutput{};
};
BOTW_CHECK_OFFSET(PrintFormatterView, mOutput, 0x04);

struct FormatSpecBuf {
    char mData[0x20]{};
};
BOTW_CHECK_SIZE(FormatSpecBuf, 0x20);

void formatIndexedKey(void* dst_buffered_str, u32 fmt_guest_addr, s32 idx) {
    botw::GuestLocal<PrintFormatterBuf> fmt_buf{};
    botw::GuestLocal<FormatSpecBuf> spec_buf{};
    botw::GuestLocal<be<s32>> idx_val{};
    auto* fmt = botw::abi::call<void*>(0x030afd4cu, fmt_buf.ptr(), dst_buffered_str);
    auto* fmt_view =
        botw::abi::call<PrintFormatterView*>(0x030afc14u, fmt, detail::globalPtr(fmt_guest_addr));
    *idx_val = idx;
    if (botw::abi::call<s32>(0x030af5b4u, fmt_view, spec_buf.ptr()) != 0) {
        const char* spec = spec_buf->mData[0] != '\0' ? spec_buf->mData : nullptr;
        botw::abi::call<void>(0x030b06f8u, idx_val.ptr(), spec, detail::ptrOf(fmt_view->mOutput));
    }
    botw::abi::call<void>(0x030af868u, fmt_view);
    botw::abi::call<void>(0x030af204u, fmt_buf->mData + 0x14, 0);
}

} // namespace

GiantDoubleGroundPunch*
GiantDoubleGroundPunch::construct(GiantDoubleGroundPunch* self,
                                  const ksys::act::ai::ActionBase::InitArg& arg) {
    if (!self) {
        self =
            botw::abi::call<GiantDoubleGroundPunch*>(kOperatorNew, static_cast<u32>(sizeof(*self)));
        if (!self)
            return nullptr;
    }

    botw::abi::call<void>(0x0221c534u, self, &arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10064368u);
#endif

    self->mASName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mASName2_s = sead::SafeString::fromGuestAddr(0x10263a00u);
    for (u32 i = 0; i < 3u; ++i) {
        self->mRotOffset_s[i] = nullptr;
        self->mPunchAimPosL_s[i] = nullptr;
        self->mPunchAimPosR_s[i] = nullptr;
    }
    self->mRotSpeedMax_s = nullptr;
    self->mTargetPos_d = nullptr;

    botw::abi::call<void>(0x0420cbd8u, self->mSlots, 4u, 0x10u, detail::globalPtr(0x0225cd00u));

    self->mFlagF1 = 0u;
    self->mFieldEc = 0u;
    self->mFlagF0 = 1u;
    self->mField118 = detail::readGlobal<f32>(0x100642d0u);
    return self;
}

void GiantDoubleGroundPunch::loadParams_() {
    botw::abi::call<void>(0x0221c7bcu, this);

    botw::GuestLocal<sead::FixedSafeString<64>> key{};
    key->mStringTop = key->mBuffer;
    key->mBufferSize = 64;
#if BOTW_GUEST_LAYOUT
    key->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    botw::abi::call<void>(0x030b0fbcu, key.ptr());
    key->mBuffer[0] = '\0';
#if BOTW_GUEST_LAYOUT
    key->mVtable = gptr<const void>::from_raw(0x10064238u);
#endif

    for (s32 i = 0; i < 4; ++i) {
        formatIndexedKey(key.ptr(), 0x10064328u, i);
        botw::abi::call<bool>(kGetStaticParamString, this, &mSlots[i].mCoBodyName_s, key.ptr());
    }

    getStaticParam(&mRotSpeedMax_s, "RotSpeedMax");
    getStaticParam(&mASName, "ASName");
    getStaticParam(&mASName2_s, "ASName2");

    for (s32 i = 0; i < 3; ++i) {
        formatIndexedKey(key.ptr(), 0x10064338u, i);
        botw::abi::call<bool>(kGetStaticParamVec3, this, &mPunchAimPosL_s[i], key.ptr());
        formatIndexedKey(key.ptr(), 0x10064348u, i);
        botw::abi::call<bool>(kGetStaticParamVec3, this, &mPunchAimPosR_s[i], key.ptr());
    }

    for (s32 i = 0; i < 3; ++i) {
        formatIndexedKey(key.ptr(), 0x10064310u, i);
        botw::abi::call<bool>(kGetStaticParamFloat, this, &mRotOffset_s[i], key.ptr());
    }

    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GiantDoubleGroundPunch::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221c7a8u, this, params);
    mFlags.reset(Flag_Changeable);

    for (u32 i = 0; i < 4u; ++i) {
        mSlots[i].mActive = 0;
    }

    if (auto* sub = detail::vcallAt<GiantSub424View*>(detail::ptrOf(mActor), 0xe8, 0x424)) {
        botw::abi::call<void>(0x032fdfbcu, sub->mSub08, 0);
        botw::abi::call<void>(0x032ff5a8u, sub->mSub08, &mASName);
    } else {
        detail::vcallAt<void>(&mASName, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, mASName.cstr(), 0, 0, 0,
                              detail::readGlobal<f32>(0x100642d4u));
    }

    mFieldEc = 0u;
    mField118 = detail::readGlobal<f32>(0x100642d0u);
    mFlagF1 = 0;
    mFlagF0 = 1;
}

void GiantDoubleGroundPunch::calc_() {
    botw::abi::call<void>(0x0221c7acu, this);

    for (u32 i = 0; i < 4u; ++i) {
        PunchSlot& slot = mSlots[i];
        void* handle = detail::ptrOf(slot.mCoBodyHandle);
        if (handle == nullptr)
            continue;
        if (static_cast<u8>(slot.mActive) == 0u) {
            botw::GuestLocal<PunchSafeString> key{};
            key->cstr = 0x100642e8u;
            key->vtbl = kPunchSafeStringVtable;
            const u32 active =
                botw::abi::call<u32>(0x0295a3e4u, detail::ptrOf(mActor), handle, key.ptr(), 0u, 0u);
            slot.mActive = static_cast<u8>(active & 0xffu);
        } else if (botw::abi::call<u32>(0x033a5a64u, handle, 0u, 0u) == 0u) {
            slot.mActive = 0u;
        }
    }

    if (static_cast<u8>(mFlagF1) == 0u &&
        botw::abi::call<u32>(0x0294e454u, detail::ptrOf(mActor)) != 0u) {
        botw::GuestLocal<PunchActorRef> ref{};
        ref->acquired = 0u;
        ref->actor = 0u;
        ref->flag = 0u;
        auto* link = botw::abi::call<PunchLinkData*>(0x0294bf4cu, detail::ptrOf(mActor));
        if (static_cast<s32>(link->handleId) == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mgr));
            void* target = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mgr),
                                                  static_cast<s32>(link->handleId),
                                                  static_cast<u32>(link->handleFlag));
            if (target != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10064270u);
                }
                if (detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                    target = nullptr;
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }
        if (botw::abi::call<u32>(0x02d3ec34u, ref.ptr()) != 0u)
            mFlagF1 = 1u;
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    if (botw::abi::call<u32>(0x02953444u, detail::ptrOf(mActor), 22u, 0u, 0u, 0u) != 0u) {
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        if (static_cast<u8>(mASName2_s.cstr()[0]) != nul && static_cast<u8>(mFlagF0) != 0u &&
            static_cast<u8>(mFlagF1) == 0u) {
            if (auto* sub = detail::vcallAt<GiantSub424View*>(detail::ptrOf(mActor), 0xe8, 0x424)) {
                botw::abi::call<void>(0x032fdfbcu, sub->mSub08, 0u);
                botw::abi::call<void>(0x032ff5a8u, sub->mSub08, &mASName2_s);
            } else {
                detail::vcallAt<void>(&mASName2_s, 0x04, 0x1c);
                botw::abi::call<void>(0x037946f0u, this, mASName2_s.cstr(), 0u, 0u, 0u,
                                      detail::readGlobal<f32>(0x100642d4u));
            }
            mFlagF0 = 0u;
        }
    }

    botw::GuestLocal<std::array<u8, 0x18>> ctx_buf{};
    const u32 has_ctx = botw::abi::call<u32>(0x0225abf4u, this, ctx_buf.ptr());
    if (botw::abi::call<u32>(0x02953444u, detail::ptrOf(mActor), 44u, 0u, 0u, 0u) != 0u)
        botw::abi::call<void>(0x0225ae6cu, this);

    botw::GuestLocal<PunchAnimKey> key_a{};
    key_a->cstr = 0x10263a00u;
    key_a->vtbl = kPunchSafeStringVtable;
    if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 44u, key_a.ptr(), 0u, 0u) != 0u) {
        if (botw::abi::call<u32>(0x030b3e18u, &mFieldEc, key_a.ptr(), 0xffffffffu) == 0u) {
            mFieldEc = 0u;
        } else {
            s32 val = static_cast<s32>(mFieldEc);
            if (val < 0)
                val = 0;
            else if (val > 2)
                val = 2;
            mFieldEc = static_cast<u32>(val);
        }
        botw::abi::call<void>(0x0225afc4u, this);
        void* obj = botw::abi::call<void*>(0x037a4ed8u, detail::ptrOf(mActor));
        if (obj != nullptr) {
            const u32 flags = (detail::readField<u32>(obj, 0xa8) | 0x40u) & 0xfffff3ffu;
            detail::writeField<u32>(obj, 0xa8, flags);
        }
    } else if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 44u, 0u, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x0225afc4u, this);
    }

    if (has_ctx != 0u)
        botw::abi::call<void>(0x02950718u, detail::ptrOf(mActor), ctx_buf.ptr());

    botw::GuestLocal<PunchAnimKey> key_b{};
    key_b->cstr = 0x10263a00u;
    key_b->vtbl = kPunchSafeStringVtable;
    if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 41u, key_b.ptr(), 0u, 0u) != 0u) {
        botw::GuestLocal<be<s32>> idx_local(0);
        if (botw::abi::call<u32>(0x030b3e18u, idx_local.ptr(), key_b.ptr(), 0xffffffffu) == 0u) {
            *idx_local = 0;
        } else {
            s32 val = static_cast<s32>(*idx_local);
            if (val < 0)
                val = 0;
            else if (val > 2)
                val = 2;
            *idx_local = val;
        }

        void* actor_now = detail::ptrOf(mActor);
        const f32 ax = std::bit_cast<f32>(detail::readField<u32>(actor_now, 0x204));
        const f32 ay = std::bit_cast<f32>(detail::readField<u32>(actor_now, 0x214));
        const f32 az = std::bit_cast<f32>(detail::readField<u32>(actor_now, 0x224));

        const f32 zero = detail::readGlobal<f32>(0x100642d0u);
        const f32 half = detail::readGlobal<f32>(0x100641b0u);
        const f32 three = detail::readGlobal<f32>(0x100642d8u);
        const f32 eps = detail::readGlobal<f32>(0x100642dcu);

        botw::GuestLocal<PunchVec3Bits> grav_vec{};
        botw::abi::call<void>(0x02b6659cu, grav_vec.ptr(), detail::ptrOf(mActor));
        botw::GuestLocal<PunchVec3Bits> up_vec{};
        punchNormalizeUp(*grav_vec, *up_vec, zero, half, three, eps);

        void* target_pos = detail::ptrOf(mTargetPos_d);
        botw::GuestLocal<PunchVec3Bits> dir_vec{};
        dir_vec->x =
            std::bit_cast<u32>(std::bit_cast<f32>(detail::readField<u32>(target_pos, 0x0)) - ax);
        dir_vec->y =
            std::bit_cast<u32>(std::bit_cast<f32>(detail::readField<u32>(target_pos, 0x4)) - ay);
        dir_vec->z =
            std::bit_cast<u32>(std::bit_cast<f32>(detail::readField<u32>(target_pos, 0x8)) - az);
        botw::abi::call<void>(0x037cfcc4u, dir_vec.ptr(), dir_vec.ptr(), up_vec.ptr());

        const f32 dx = std::bit_cast<f32>(static_cast<u32>(dir_vec->x));
        const f32 dy = std::bit_cast<f32>(static_cast<u32>(dir_vec->y));
        const f32 dz = std::bit_cast<f32>(static_cast<u32>(dir_vec->z));
        const f32 dir_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (dir_sq > zero) {
            const f32 inv = punchInvSqrt(dir_sq, half, three);
            dir_vec->x = std::bit_cast<u32>(dx * inv);
            dir_vec->y = std::bit_cast<u32>(dy * inv);
            dir_vec->z = std::bit_cast<u32>(dz * inv);
        }

        const u32 rot_idx = static_cast<u32>(static_cast<s32>(*idx_local));
        const f32 rot_offset = std::bit_cast<f32>(
            detail::readField<u32>(detail::ptrOf(mRotOffset_s[rot_idx < 3u ? rot_idx : 0u]), 0x0));
        botw::GuestLocal<std::array<be<f32>, 4>> quat_buf{};
        botw::abi::call<void>(0x0201766cu, quat_buf.ptr(), up_vec.ptr(), rot_offset);
        punchRotateVecByQuat(*quat_buf, *dir_vec);
        botw::abi::call<void>(0x037d0130u, detail::fieldPtr(this, 0xf4), dir_vec.ptr(),
                              up_vec.ptr(), 0u);

        void* front_actor = detail::ptrOf(mActor);
        botw::GuestLocal<PunchVec3Bits> front_vec{};
        front_vec->x = detail::readField<u32>(front_actor, 0x200);
        front_vec->y = detail::readField<u32>(front_actor, 0x210);
        front_vec->z = detail::readField<u32>(front_actor, 0x220);

        botw::abi::call<void>(0x02b6659cu, grav_vec.ptr(), detail::ptrOf(mActor));
        botw::GuestLocal<PunchVec3Bits> up_front{};
        punchNormalizeUp(*grav_vec, *up_front, zero, half, three, eps);
        botw::abi::call<void>(0x037cfcc4u, front_vec.ptr(), front_vec.ptr(), up_front.ptr());

        const f32 fx = std::bit_cast<f32>(static_cast<u32>(front_vec->x));
        const f32 fy = std::bit_cast<f32>(static_cast<u32>(front_vec->y));
        const f32 fz = std::bit_cast<f32>(static_cast<u32>(front_vec->z));
        const f32 front_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (front_sq > zero) {
            const f32 inv = punchInvSqrt(front_sq, half, three);
            front_vec->x = std::bit_cast<u32>(fx * inv);
            front_vec->y = std::bit_cast<u32>(fy * inv);
            front_vec->z = std::bit_cast<u32>(fz * inv);
        }

        botw::GuestLocal<PunchVec3Bits> front_arg{};
        front_arg->x = front_vec->x;
        front_arg->y = front_vec->y;
        front_arg->z = front_vec->z;
        botw::GuestLocal<be<f32>> angle_out{};
        botw::GuestLocal<PunchVec3Bits> axis_out{};
        botw::abi::call<void>(0x037cd9b8u, axis_out.ptr(), angle_out.ptr(), front_arg.ptr(),
                              dir_vec.ptr(), up_vec.ptr());

        const f32 remain = std::bit_cast<f32>(detail::readField<u32>(key_b.ptr(), 0x08));
        f32 turn_spd = static_cast<f32>(*angle_out) / remain;
        mField118 = turn_spd;
        const f32 max_spd =
            std::bit_cast<f32>(detail::readField<u32>(detail::ptrOf(mRotSpeedMax_s), 0x0));
        if (turn_spd > max_spd)
            turn_spd = max_spd;
        mField118 = turn_spd;
        botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x11c), detail::ptrOf(mActor));
    }

    if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 41u, 0u, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x11c), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b80eacu, detail::fieldPtr(this, 0x11c),
                              detail::fieldPtr(this, 0xf4), static_cast<f32>(mField118));
        botw::abi::call<void>(0x02b81574u, detail::fieldPtr(this, 0x11c), detail::ptrOf(mActor));
    } else {
        botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor),
                              detail::readGlobal<f32>(0x100642e0u));
    }

    botw::GuestLocal<PunchVec3Bits> neg_up{};
    neg_up->x = punchNegF32Bits(detail::readGlobal<u32>(0x10549de8u));
    neg_up->y = punchNegF32Bits(detail::readGlobal<u32>(0x10549decu));
    neg_up->z = punchNegF32Bits(detail::readGlobal<u32>(0x10549df0u));
    botw::abi::call<void>(0x02b74230u, detail::ptrOf(mActor), neg_up.ptr(),
                          detail::readGlobal<f32>(0x100642e4u));
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
        setFinished();
}

bool GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890fcu, 0x104890f8u, 0x100641f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488d84u, 0x10488d88u, 0x100641e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x100641d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100641c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100641b8u>>(type);
}

BOTW_EXPORT(0x0225a6f8, &GiantDoubleGroundPunch::construct);
BOTW_EXPORT(0x0225aac8, &GiantDoubleGroundPunch::enter_);
BOTW_EXPORT(0x0225b41c, &GiantDoubleGroundPunch::calc_);
BOTW_EXPORT(0x0225bfa8, &GiantDoubleGroundPunch::loadParams_);
BOTW_EXPORT(0x0225cbc0, &GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
