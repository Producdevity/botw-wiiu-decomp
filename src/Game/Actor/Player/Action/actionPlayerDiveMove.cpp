// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDiveMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

#if BOTW_GUEST_LAYOUT
f32 diveMoveInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(estimate * estimate);
    const f32 half_est = static_cast<f32>(estimate * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * half_est;
}

u32 diveMoveSurfaceYaw(f32 dx, f32 dz) {
    const auto atanIdx = [](f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); };
    if (dz == 0.0f && dx == 0.0f)
        return 0u;
    if (dz < 0.0f) {
        if (dx < 0.0f)
            return dz > dx ? 0xc0000000u - atanIdx(dz / dx) : 0x80000000u + atanIdx(dx / dz);
        return -dz < dx ? 0x40000000u + atanIdx(-(dz / dx)) : 0x80000000u - atanIdx(-(dx / dz));
    }
    if (dx < 0.0f)
        return dz < -dx ? 0xc0000000u + atanIdx(-(dz / dx)) : 0u - atanIdx(-(dx / dz));
    return dz < dx ? 0x40000000u - atanIdx(dz / dx) : atanIdx(dx / dz);
}
#endif

} // namespace

void PlayerDiveMove::loadParams_() {
    getStaticParam(&mAnmDrivenDist_s, "AnmDrivenDist");
    getStaticParam(&mFinishDist_s, "FinishDist");
#if BOTW_GUEST_LAYOUT
    botw::GuestCString name("TargetPos");
    botw::GuestLocal<sead::SafeString> key(name.cstr());
    botw::GuestLocal<gptr<sead::Vector3f>> fallback(
        botw::abi::call<sead::Vector3f*>(kGetDefaultVec3));
    botw::GuestLocal<ksys::act::ai::GhsPmf> getter(ksys::act::ai::GhsPmf{0, -1, 0x02c86830u});
    getDynamicParamImpl<0x02c86908u, false>(&mTargetPos_d, key.ptr(), getter.ptr(), fallback.ptr());
#else
    getDynamicParam(&mTargetPos_d, "TargetPos");
#endif
}

bool PlayerDiveMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fee0u, 0x10490f84u, 0x101cd854u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd814u>>(type);
}

bool PlayerDiveMove::isChangeable() const { return false; }

void PlayerDiveMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x400u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_2 | 0x2000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_3 | 0x2000000u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cd868u), 1u,
                          -1.0f);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_4 == 0) {
        detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
        return;
    }
    u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0xe8);
    detail::writeField<u32>(detail::globalPtr(res_4), 0xe8,
                            static_cast<u32>(((val_5 | 8u) | 0x20000u)));
    detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
}

void PlayerDiveMove::calc_() {
#if BOTW_GUEST_LAYOUT
    const u32 zero_bits = detail::readGlobal<u32>(0x101cd874u);
    const f32 zero = std::bit_cast<f32>(zero_bits);
    const f32 half = detail::readGlobal<f32>(0x101cd878u);
    const f32 three = detail::readGlobal<f32>(0x101cd87cu);

    const u32 state = static_cast<u32>(mState);
    if (state == 0u) {
        void* actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x1ae4, zero_bits);
        detail::writeField<u32>(actor, 0x1ae8, zero_bits);

        actor = detail::ptrOf(mActor);
        void* target = detail::ptrOf(mTargetPos_d);
        const f32 dx = detail::readField<f32>(target, 0x00) - detail::readField<f32>(actor, 0x1238);
        const f32 dz = detail::readField<f32>(target, 0x08) - detail::readField<f32>(actor, 0x1240);

        const u32 yaw = diveMoveSurfaceYaw(dx, dz);
        const f32 neg_one = detail::readGlobal<f32>(0x101cd864u);
        void* turn_actor = (dz == zero && dx == zero) ? actor : detail::ptrOf(mActor);
        botw::GuestLocal<be<u32>> yaw_arg(yaw);
        if (botw::abi::call<u32>(0x02d4db2cu, turn_actor, yaw_arg.ptr(), -1, 0x04000000u,
                                 neg_one) != 0u) {
            const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
            f32 inv_dist = zero;
            if (dist_sq > zero) {
                inv_dist = diveMoveInvSqrt(dist_sq, half, three);
            }
            const f32 anm_dist = detail::readField<f32>(detail::ptrOf(mAnmDrivenDist_s), 0x0);
            const f32 ratio = (inv_dist * dist_sq) / anm_dist;
            detail::writeField<f32>(detail::ptrOf(mActor), 0x12b8, ratio);
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101cd880u), 1u, neg_one);
            mState = 1u;
        }
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    } else if (state == 1u) {
        botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
        void* actor = detail::ptrOf(mActor);
        const f32 scaled =
            detail::readField<f32>(actor, 0x1ae4) * detail::readField<f32>(actor, 0x12b8);
        detail::writeField<f32>(actor, 0x1ae4, scaled);
        detail::writeField<f32>(actor, 0x1ae8, scaled);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

        actor = detail::ptrOf(mActor);
        void* target = detail::ptrOf(mTargetPos_d);
        const f32 dx = detail::readField<f32>(target, 0x00) - detail::readField<f32>(actor, 0x1238);
        const f32 dz = detail::readField<f32>(target, 0x08) - detail::readField<f32>(actor, 0x1240);
        const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
        f32 inv_dist = zero;
        if (dist_sq > zero) {
            inv_dist = diveMoveInvSqrt(dist_sq, half, three);
        }
        const f32 finish_dist = detail::readField<f32>(detail::ptrOf(mFinishDist_s), 0x0);
        if (!(inv_dist * dist_sq > finish_dist)) {
            setFinished();
        } else if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                        0u, 0u) != 0u) {
            setFailed();
        }
    }

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        return;
    }
    void* mgr = botw::abi::call<void*>(0x0344e750u, phys);
    if (mgr == nullptr) {
        return;
    }
    if (detail::readPtr(mgr, 0x08) == nullptr) {
        return;
    }
    void* ctx = detail::fieldPtr(mgr, 0x34);
    botw::GuestLocal<std::array<u8, 0x14>> check_it{};
    botw::abi::call<void>(0x034cefacu, check_it.ptr(), ctx, detail::readPtr(mgr, 0x08));
    if (detail::readField<u32>(check_it.ptr(), 0x00) ==
        detail::readField<u32>(check_it.ptr(), 0x08)) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x14>> it{};
    botw::GuestLocal<std::array<u8, 0x14>> end_it{};
    botw::abi::call<void>(0x034cefacu, it.ptr(), ctx, detail::readPtr(mgr, 0x08));
    botw::abi::call<void>(0x034cf0b4u, end_it.ptr(), ctx, detail::readPtr(mgr, 0x08), 1u);

    const u32 end = detail::readField<u32>(end_it.ptr(), 0x00);
    while (detail::readField<u32>(it.ptr(), 0x00) != end) {
        const u32 cur = detail::readField<u32>(it.ptr(), 0x00);
        void* entry = detail::readPtr(botw::guest_to_host<void>(cur), 0x00);
        void* body = detail::readPtr(entry, 0x04);
        if (body != nullptr) {
            if (botw::abi::call<u32>(0x03487148u, body) == 0u ||
                botw::abi::call<u32>(0x03487148u, body) == 2u ||
                botw::abi::call<u32>(0x03487148u, body) == 12u) {
                setFailed();
            }
        }
        u32 next = detail::readField<u32>(it.ptr(), 0x00);
        const u32 cap = detail::readField<u32>(it.ptr(), 0x08);
        do {
            next += 4u;
            detail::writeField<u32>(it.ptr(), 0x00, next);
            if (next == cap) {
                break;
            }
        } while (
            (detail::readField<u8>(detail::readPtr(botw::guest_to_host<void>(next), 0x00), 0x44) &
             1u) != 0u);
    }
#endif
}

void PlayerDiveMove::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0xe8);
    detail::writeField<u32>(detail::globalPtr(res_1), 0xe8,
                            static_cast<u32>(((val_2 & 0xfffffff7u) & 0xfffdffffu)));
}

BOTW_EXPORT(0x02c85d44, &PlayerDiveMove::enter_);
BOTW_EXPORT(0x02c85de4, &PlayerDiveMove::calc_);
BOTW_EXPORT(0x02c86408, &PlayerDiveMove::leave_);
BOTW_EXPORT(0x02c86444, &PlayerDiveMove::loadParams_);

BOTW_EXPORT(0x02c86aa0, &PlayerDiveMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c86be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c86c34, &PlayerDiveMove::isChangeable);

} // namespace uking::action
