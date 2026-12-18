// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBirdEscape.h"

#include <cmath>
#include <cstring>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "math/seadVector.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

[[maybe_unused]] f32 ppcInvSqrt(f32 x) {
    const f32 r0 = static_cast<f32>(1.0 / std::sqrt(static_cast<double>(x)));
    return std::fmaf(-(r0 * r0), x, 3.0f) * (r0 * 0.5f);
}

struct BirdActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(BirdActorVtableView, mVtable, 0xe8);

struct BirdSub43CView {
    BOTW_PAD(0x0, 0x4);
    be<u32> mField4;
};
BOTW_CHECK_OFFSET(BirdSub43CView, mField4, 0x4);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

} // namespace

void BirdEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* nav = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
    if (nav == nullptr) {
        aiSetFailed(this);
        return;
    }

    botw::GuestLocal<be<u32>> mode;
    *mode = 3u;
    botw::abi::call<void>(0x02b61634u, mSub34, nav, mode.ptr());

    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x0344c0b8u, nav, pos.ptr());

    const auto* target = rawPtr(mTargetPos_d);
    f32 dir_x = static_cast<f32>(pos->x) - static_cast<f32>(target->x);
    f32 dir_y = 0.0f;
    f32 dir_z = static_cast<f32>(pos->z) - static_cast<f32>(target->z);

    const f32 len_sq = std::fmaf(dir_x, dir_x, dir_z * dir_z);
    if (len_sq > 0.0f) {
        const f32 inv = ppcInvSqrt(len_sq);
        dir_x *= inv;
        dir_y *= inv;
        dir_z *= inv;
    }

    const bool valid_dir = (dir_x == dir_x && dir_y == dir_y && dir_z == dir_z) &&
                           (dir_x < -0.1f || dir_x > 0.1f || dir_y < -0.1f || dir_y > 0.1f ||
                            dir_z < -0.1f || dir_z > 0.1f);
    if (!valid_dir) {
        void* actor = rawPtr(mActor);
        dir_x = fieldAt<be<f32>>(actor, 0x200u);
        dir_y = fieldAt<be<f32>>(actor, 0x210u);
        dir_z = fieldAt<be<f32>>(actor, 0x220u);
    }

    botw::GuestLocal<sead::Vector3f> ray_from;
    ray_from->x = static_cast<f32>(pos->x) - dir_x * 0.5f;
    ray_from->y = static_cast<f32>(pos->y) - dir_y * 0.5f;
    ray_from->z = static_cast<f32>(pos->z) - dir_z * 0.5f;

    botw::GuestLocal<sead::Vector3f> ray_to;
    ray_to->x = static_cast<f32>(pos->x) + dir_x * 7.0f;
    ray_to->y = static_cast<f32>(pos->y) + dir_y * 7.0f;
    ray_to->z = static_cast<f32>(pos->z) + dir_z * 7.0f;

    botw::GuestLocal<sead::Vector3f> hit_normal;
    if (botw::abi::call<u32>(0x02b674bcu, ray_from.ptr(), ray_to.ptr(), 0u, hit_normal.ptr(), 0u,
                             1.0f) != 0u) {
        dir_x = -dir_x;
        dir_y = -dir_y;
        dir_z = -dir_z;

        f32 nx = hit_normal->x;
        f32 ny = 0.0f;
        f32 nz = hit_normal->z;
        const f32 n_sq = std::fmaf(nx, nx, nz * nz);
        if (n_sq > 0.0f) {
            const f32 inv = ppcInvSqrt(n_sq);
            const f32 n_len = n_sq * inv;
            nx *= inv;
            ny *= inv;
            nz *= inv;
            if (n_len > 0.0f) {
                const f32 dot = std::fmaf(dir_z, nz, dir_x * nx + dir_y * ny);
                const f32 cos_limit = botw::abi::call<f32>(0x04210d48u, 0.6981316804885864f);
                if (dot < cos_limit) {
                    dir_x = nx;
                    dir_y = ny;
                    dir_z = nz;
                }
            }
        }
    }

    {
        void* comp3b0 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3b0u));
        auto& flags = fieldAt<be<u32>>(comp3b0, 0x10u);
        flags = static_cast<u32>(flags) | 0x40u;
    }
    {
        auto& flags = fieldAt<be<u32>>(rawPtr(mActor), 0x364u);
        flags = static_cast<u32>(flags) | 0x2000u;
    }

    const s32 force_end = static_cast<s32>(*rawPtr(mForceEndTimer_s));
    if (force_end < 0) {
        mTimer = -1.0f;
        mTimer40 = -1.0f;
        mTimer44 = 0.0f;
    } else {
        const f32 t = static_cast<f32>(force_end);
        mTimer = t;
        mTimer40 = t;
        mTimer44 = -1.0f;
    }

    if (readRawBool(rawPtr(mIsUseEscapeBefore_s)) != 0u && mFlag48 == 0u) {
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02514b44u);
        pack->count = 0;

        botw::GuestLocal<sead::Vector3f> target_pos;
        target_pos->x = static_cast<f32>(pos->x) + dir_x * 5.0f;
        target_pos->y = static_cast<f32>(pos->y) + dir_y * 5.0f;
        target_pos->z = static_cast<f32>(pos->z) + dir_z * 5.0f;

        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100d4c3cu>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_pos.ptr(), key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x100d4c48u>("逃走前"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02514be0u, 0u, 0u);
    } else {
        aiChangeChildRaw(this, rodataStr<0x100d4c34u>("逃走"));
    }
}

void BirdEscape::calc_() {
    constexpr f32 kEps = std::numeric_limits<f32>::epsilon();
    if (static_cast<f32>(mTimer) > kEps) {
        botw::abi::call<void>(0x037924b4u, &mTimer);
        if (!(static_cast<f32>(mTimer) > kEps)) {
#if BOTW_GUEST_LAYOUT
            auto* actor =
                reinterpret_cast<BirdActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
            const u32 fn1 =
                *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x43cu);
            if (botw::abi::call<void*>(fn1, actor) != nullptr) {
                actor =
                    reinterpret_cast<BirdActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
                const u32 fn2 =
                    *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x43cu);
                auto* sub = botw::abi::call<BirdSub43CView*>(fn2, actor);
                sub->mField4 = 0u;
            }
#endif
            botw::abi::call<void>(0x037979f8u, static_cast<ksys::act::Actor*>(mActor), 4, 0, 0);
        }
    }

    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<s32, 0x2cu>(child) == 0 && vcallSelf<s32, 0x24u>(child) == 0) {
        vcallSelf<void, 0x34u>(child);
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> k1(sead::SafeString::fromGuestAddr(0x100d4c60u));
        if (botw::abi::call<s32>(0x037b82e8u, this, k1.ptr()) != 0) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x100d4c58u, "Escape"),
                                  static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
            return;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> k2(sead::SafeString::fromGuestAddr(0x100d4c58u));
        if (botw::abi::call<s32>(0x037b82e8u, this, k2.ptr()) != 0 &&
            readRawBool(mIsUseEscapeEnd_s) != 0u) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x100d4c6cu, "EscapeEnd"),
                                  static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
            return;
        }
    }

    botw::abi::call<void>(0x030ea2ccu, this);
}

bool BirdEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b648u, 0x1048b644u, 0x100d4bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d4be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d4bd4u>>(type);
}

void BirdEscape::loadParams_() {
    getStaticParam(&mForceEndTimer_s, "ForceEndTimer");
    getStaticParam(&mIsUseEscapeBefore_s, "IsUseEscapeBefore");
    getStaticParam(&mIsUseEscapeEnd_s, "IsUseEscapeEnd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getMapUnitParam(&mIsLocatorCreate_m, "IsLocatorCreate");
}

bool BirdEscape::isChangeable() const { return false; }

BOTW_EXPORT(0x02514018, &BirdEscape::enter_);
BOTW_EXPORT(0x02514600, &BirdEscape::calc_);
BOTW_EXPORT(0x02514e74, &BirdEscape::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025148e0, &BirdEscape::loadParams_);

BOTW_EXPORT(0x02514f30, &BirdEscape::isChangeable);

} // namespace uking::ai
