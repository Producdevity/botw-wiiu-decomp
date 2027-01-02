// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cmath>
#include <cstring>

namespace uking::action {

namespace {

struct BeamParamEntryView {
    BOTW_PAD(0x00, 0x4c);
    be<u32> mField4c{};
    BOTW_PAD(0x50, 0x1c);
    be<u32> mField6c{};
};
BOTW_CHECK_OFFSET(BeamParamEntryView, mField4c, 0x4c);
BOTW_CHECK_OFFSET(BeamParamEntryView, mField6c, 0x6c);

struct BeamParamHolderView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount240{};
    gptr<gptr<BeamParamEntryView>> mArr244{};
};
BOTW_CHECK_OFFSET(BeamParamHolderView, mCount240, 0x240);
BOTW_CHECK_OFFSET(BeamParamHolderView, mArr244, 0x244);

struct BeamSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<BeamParamHolderView> mHolder78{};
};
BOTW_CHECK_OFFSET(BeamSub39cView, mHolder78, 0x78);

struct BeamActorView {
    BOTW_PAD(0x00, 0x1f8);
    u8 mMtx1f8[0x30]{};
    BOTW_PAD(0x228, 0x174);
    gptr<BeamSub39cView> mSub39c{};
};
BOTW_CHECK_OFFSET(BeamActorView, mMtx1f8, 0x1f8);
BOTW_CHECK_OFFSET(BeamActorView, mSub39c, 0x39c);

struct BeamBodyMaskView {
    BOTW_PAD(0x00, 0x08);
    gptr<void> mList08{};
    be<u32> mMask0c[2]{};
    be<u32> mMask14[2]{};
    BOTW_PAD(0x1c, 0x18);
    u8 mFilter34[1]{};
};
BOTW_CHECK_OFFSET(BeamBodyMaskView, mList08, 0x08);
BOTW_CHECK_OFFSET(BeamBodyMaskView, mMask0c, 0x0c);
BOTW_CHECK_OFFSET(BeamBodyMaskView, mMask14, 0x14);
BOTW_CHECK_OFFSET(BeamBodyMaskView, mFilter34, 0x34);

struct BeamBodyView {
    BOTW_PAD(0x00, 0x64);
    gptr<BeamBodyMaskView> mSub64{};
};
BOTW_CHECK_OFFSET(BeamBodyView, mSub64, 0x64);

struct BeamMatrix34f {
    be<f32> data[12]{};
};

struct BeamMatrix33f {
    be<f32> data[9]{};
};

struct BeamContactIter {
    be<u32> node{};
    be<u32> reserved{};
    be<u32> end{};
    u8 pad[8]{};
};
BOTW_CHECK_SIZE(BeamContactIter, 0x14);

#if BOTW_GUEST_LAYOUT
f32 beamInvSqrt(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * 0.5);
    return -std::fmaf(est_sq, x, -3.0f) * half_est;
}

void clearBeamCollisionBit(BeamBodyMaskView* sub64, s32 layer) {
    botw::GuestLocal<be<s32>> layer_slot(layer);
    const u32 idx = botw::abi::call<u32>(0x0332ebe4u, layer_slot.ptr());
    const u32 slot = idx < 2u ? idx : 0u;
    botw::GuestLocal<be<s32>> layer_bit(layer);
    const u32 bit = botw::abi::call<u32>(0x0332ec60u, layer_bit.ptr());
    const u32 sh = bit & 0x3fu;
    const u32 mask = sh < 32u ? (1u << sh) : 0u;
    sub64->mMask0c[slot] = static_cast<u32>(sub64->mMask0c[slot]) & ~mask;
}
#endif

} // namespace

void BeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mForceExplodeFrame_s, "ForceExplodeFrame");
    getAITreeVariable(&mIsReflectThrownBullet_a, "IsReflectThrownBullet");
}

void BeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(this, 0x0c, 0x144, params);
    const f32 timer_init = detail::readGlobal<f32>(0x10024328u);
    auto* actor = reinterpret_cast<BeamActorView*>(detail::ptrOf(mActor));
    mFlag3f = 0;
    mFlag3d = 0;
    mFlag3c = 0;
    mFlag3e = 0;
    mTimer40 = timer_init;

    botw::GuestLocal<BeamMatrix34f> mtx;
    std::memcpy(mtx->data, actor->mMtx1f8, sizeof(mtx->data));
    botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody30), mtx.ptr(), 1);
    botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody34), mtx.ptr(), 1);

    const f32 spd = static_cast<f32>(mSpeed);
    const f32 rate = detail::readGlobal<f32>(0x1002432cu);
    botw::GuestLocal<sead::Vector3f> vel;
    vel->x = static_cast<f32>(mDir.x) * spd;
    vel->y = static_cast<f32>(mDir.y) * spd;
    vel->z = static_cast<f32>(mDir.z) * spd;
    botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody30), vel.ptr(), rate);
    botw::abi::call<void>(0x0348cfa4u, detail::ptrOf(mBody30), timer_init);
    botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody34), vel.ptr(), rate);

    if (auto* body38 = detail::ptrOf(mBody38)) {
        botw::abi::call<void>(0x03486cd4u, body38, mtx.ptr(), 1);
        botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody38), vel.ptr(), rate);
    }

    if (botw::abi::call<void*>(0x02c199c0u, detail::ptrOf(mActor)) != nullptr) {
        auto* atk = botw::abi::call<void*>(0x02c199c0u, detail::ptrOf(mActor));
        auto* cur_actor = reinterpret_cast<BeamActorView*>(detail::ptrOf(mActor));
        auto* holder = detail::ptrOf(detail::ptrOf(cur_actor->mSub39c)->mHolder78);
        const u32 idx1 = static_cast<u32>(holder->mCount240) > 8u ? 8u : 0u;
        auto* entry1 = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx1]);
        const u32 idx2 = static_cast<u32>(holder->mCount240) > 8u ? 8u : 0u;
        auto* entry2 = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx2]);

        const u32 attack_type = detail::vcallAt<u32>(this, 0x0c, 0x15c);
        const u32 attack_power = detail::vcallAt<u32>(this, 0x0c, 0x14c);
        const u32 value38 = detail::vcallAt<u32>(this, 0x0c, 0x154);
        const u32 shield_dmg = static_cast<u32>(*detail::ptrOf(mShieldDamage_s));
        const u32 min_dmg = static_cast<u32>(*detail::ptrOf(mAtMinDamage_s));
        botw::abi::call<void>(
            0x02c14f90u, atk, 4096u, attack_type, attack_power, static_cast<u32>(entry1->mField4c),
            static_cast<u32>(entry2->mField6c), shield_dmg, -1, timer_init, 0u, min_dmg, value38);
    }

    auto* body30 = reinterpret_cast<BeamBodyView*>(detail::ptrOf(mBody30));
    if (auto* sub64 = detail::ptrOf(body30->mSub64)) {
        botw::GuestLocal<be<s32>> v4a(4);
        const u32 mask = botw::abi::call<u32>(0x0332ec0cu, v4a.ptr());
        botw::GuestLocal<be<s32>> v4b(4);
        const u32 idx = botw::abi::call<u32>(0x0332ebe4u, v4b.ptr());
        const u32 slot = idx < 2u ? idx : 0u;
        sub64->mMask0c[slot] = static_cast<u32>(sub64->mMask0c[slot]) | mask;
        sub64->mMask14[slot] = static_cast<u32>(sub64->mMask14[slot]) & ~mask;
    }

    mFlags.reset(Flag_Changeable);
}

void BeamMove::calc_() {
#if BOTW_GUEST_LAYOUT
    if (detail::ptrOf(mBody30) == nullptr || detail::ptrOf(mBody34) == nullptr) {
        detail::setFailed(this);
        return;
    }

    const f32 eps = detail::readGlobal<f32>(0x1002432cu);
    if (botw::abi::call<bool>(0x02c19940u, detail::ptrOf(mActor))) {
        void* const hit = botw::abi::call<void*>(0x02c19904u, detail::ptrOf(mActor), 0u);
        if (detail::vcallAt<bool>(this, 0x0c, 0x104, hit)) {
            detail::vcallAt<void>(this, 0x0c, 0x10c, hit);
            mFlag3e = 0;
            return;
        }
        if (!detail::vcallAt<bool>(this, 0x0c, 0x114, hit)) {
            detail::vcallAt<void>(this, 0x0c, 0x124, hit);
            return;
        }

        void* const rng = detail::readGlobalPtr(0x1046c948u);
        const u32 r1 = botw::abi::call<u32>(0x030c499cu, rng);
        const f32 unit_f =
            std::bit_cast<f32>((r1 >> 9) | 0x3f800000u) - detail::readGlobal<f32>(0x1002434cu);
        const f32 half = detail::readGlobal<f32>(0x10024348u);
        const f32 qtr = detail::readGlobal<f32>(0x10024350u);
        const f32 rand_scale = std::fmaf(unit_f, qtr, half);

        const u32 r2 = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
        const f32 sign = static_cast<f32>(static_cast<f64>(static_cast<s32>((r2 & 2u) - 1u)));
        const f32 pi = detail::readGlobal<f32>(0x10024360u);
        const f32 zero = detail::readGlobal<f32>(0x10024328u);

        botw::GuestLocal<sead::Vector3f> euler;
        euler->x = zero;
        euler->y = (pi * rand_scale) * sign;
        euler->z = zero;
        botw::GuestLocal<BeamMatrix33f> rot_mtx;
        botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), euler.ptr());

        const f32 dx = static_cast<f32>(mDir.x);
        const f32 dz = static_cast<f32>(mDir.z);
        const f32 sq_xz = std::fmaf(dx, dx, dz * dz);
        mDir.y = zero;
        if (sq_xz > zero) {
            const f32 inv_xz = beamInvSqrt(sq_xz);
            mDir.x = static_cast<f32>(mDir.x) * inv_xz;
            mDir.y = static_cast<f32>(mDir.y) * inv_xz;
            mDir.z = static_cast<f32>(mDir.z) * inv_xz;
        }

        const f32 pitch_bias = detail::readGlobal<f32>(0x10024368u);
        const f32 cur_x = static_cast<f32>(mDir.x);
        const f32 cur_z = static_cast<f32>(mDir.z);
        const f32 new_x = std::fmaf(static_cast<f32>(rot_mtx->data[2]), cur_z,
                                    std::fmaf(static_cast<f32>(rot_mtx->data[0]), cur_x,
                                              static_cast<f32>(rot_mtx->data[1]) * pitch_bias));
        const f32 new_y = std::fmaf(static_cast<f32>(rot_mtx->data[5]), cur_z,
                                    std::fmaf(static_cast<f32>(rot_mtx->data[3]), cur_x,
                                              static_cast<f32>(rot_mtx->data[4]) * pitch_bias));
        const f32 new_z = std::fmaf(static_cast<f32>(rot_mtx->data[8]), cur_z,
                                    std::fmaf(static_cast<f32>(rot_mtx->data[6]), cur_x,
                                              static_cast<f32>(rot_mtx->data[7]) * pitch_bias));
        mDir.x = new_x;
        mDir.y = new_y;
        mDir.z = new_z;

        const f32 sq_len = std::fmaf(new_z, new_z, std::fmaf(new_x, new_x, new_y * new_y));
        if (sq_len > zero) {
            const f32 inv_len = beamInvSqrt(sq_len);
            mDir.x = static_cast<f32>(mDir.x) * inv_len;
            mDir.y = static_cast<f32>(mDir.y) * inv_len;
            mDir.z = static_cast<f32>(mDir.z) * inv_len;
        }

        mSpeed = static_cast<f32>(mSpeed) * detail::readGlobal<f32>(0x1002436cu);

        botw::GuestLocal<BeamMatrix34f> basis_mtx;
        botw::abi::call<void>(0x037d045cu, basis_mtx.ptr(), &mDir, detail::globalPtr(0x10549de8u),
                              hit, 0u);
        botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody30), basis_mtx.ptr(), 1u);
        botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody34), basis_mtx.ptr(), 1u);

        const f32 spd = static_cast<f32>(mSpeed);
        botw::GuestLocal<sead::Vector3f> vel;
        vel->x = static_cast<f32>(mDir.x) * spd;
        vel->y = static_cast<f32>(mDir.y) * spd;
        vel->z = static_cast<f32>(mDir.z) * spd;
        botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody30), vel.ptr(), eps);
        botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody34), vel.ptr(), eps);

        if (auto* const body38 = detail::ptrOf(mBody38)) {
            botw::abi::call<void>(0x03486cd4u, body38, basis_mtx.ptr(), 1u);
            botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody38), vel.ptr(), eps);
        }

        auto* const body30 = reinterpret_cast<BeamBodyView*>(detail::ptrOf(mBody30));
        if (auto* const sub64 = detail::ptrOf(body30->mSub64)) {
            clearBeamCollisionBit(sub64, 4);
            auto* const body30_after = reinterpret_cast<BeamBodyView*>(detail::ptrOf(mBody30));
            clearBeamCollisionBit(detail::ptrOf(body30_after->mSub64), 3);
        }

        mFlag3c = 1;
        mFlag3e = 0;
        return;
    }

    auto* const body30 = reinterpret_cast<BeamBodyView*>(detail::ptrOf(mBody30));
    auto* const sub64 = detail::ptrOf(body30->mSub64);
    if (sub64 != nullptr && detail::ptrOf(sub64->mList08) != nullptr) {
        botw::GuestLocal<BeamContactIter> iter_check;
        botw::abi::call<void>(0x034cefacu, iter_check.ptr(), sub64->mFilter34,
                              detail::ptrOf(sub64->mList08));
        if (static_cast<u32>(iter_check->node) != static_cast<u32>(iter_check->end)) {
            botw::GuestLocal<sead::Vector3f> stop_pos{};
            auto* const cur_body30 = reinterpret_cast<BeamBodyView*>(detail::ptrOf(mBody30));
            auto* const cur_sub64 = detail::ptrOf(cur_body30->mSub64);
            if (cur_sub64 != nullptr && detail::ptrOf(cur_sub64->mList08) != nullptr) {
                botw::GuestLocal<BeamContactIter> iter_recheck;
                botw::abi::call<void>(0x034cefacu, iter_recheck.ptr(), cur_sub64->mFilter34,
                                      detail::ptrOf(cur_sub64->mList08));
                if (static_cast<u32>(iter_recheck->node) != static_cast<u32>(iter_recheck->end)) {
                    botw::GuestLocal<BeamContactIter> iter_begin;
                    botw::abi::call<void>(0x034cefacu, iter_begin.ptr(), cur_sub64->mFilter34,
                                          detail::ptrOf(cur_sub64->mList08));
                    botw::GuestLocal<BeamContactIter> iter_end;
                    botw::abi::call<void>(0x034cf0b4u, iter_end.ptr(), cur_sub64->mFilter34,
                                          detail::ptrOf(cur_sub64->mList08), 1u);
                    if (static_cast<u32>(iter_begin->node) != static_cast<u32>(iter_end->node)) {
                        botw::abi::call<void>(0x034cf17cu, iter_begin.ptr(), stop_pos.ptr(), 0u);
                    }
                }
            }

            botw::GuestLocal<BeamMatrix34f> mtx;
            botw::abi::call<void>(0x03488a30u, detail::ptrOf(mBody30), mtx.ptr());
            mtx->data[3] = stop_pos->x;
            mtx->data[7] = stop_pos->y;
            mtx->data[11] = stop_pos->z;
            botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody30), mtx.ptr(), 1u);
            botw::abi::call<void>(0x03486cd4u, detail::ptrOf(mBody34), mtx.ptr(), 1u);
            botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody30),
                                  detail::globalPtr(0x10549dd0u), eps);
            botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody34),
                                  detail::globalPtr(0x10549dd0u), eps);
            if (auto* const body38 = detail::ptrOf(mBody38)) {
                botw::abi::call<void>(0x03486cd4u, body38, mtx.ptr(), 1u);
                botw::abi::call<void>(0x03489708u, detail::ptrOf(mBody38),
                                      detail::globalPtr(0x10549dd0u), eps);
            }
            detail::setFinished(this);
            return;
        }
    }

    botw::abi::call<void>(0x02110e1cu, this);
#endif
}

void BeamMove::leave_() {}

bool BeamMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x10024318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100242f8u>>(type);
}

BOTW_EXPORT(0x02110b50, &BeamMove::enter_);
BOTW_EXPORT(0x02110eb8, &BeamMove::calc_);
BOTW_EXPORT(0x021115a8, &BeamMove::loadParams_);

BOTW_EXPORT(0x021108f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021115a4, &BeamMove::leave_);
BOTW_EXPORT(0x021122c0, &BeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
