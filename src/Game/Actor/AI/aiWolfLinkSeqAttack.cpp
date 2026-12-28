// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkSeqAttack.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct WolfLinkActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(WolfLinkActorRefLocal, 0x0c);

struct WolfLinkVec3BitsLocal {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(WolfLinkVec3BitsLocal, 0x0c);

struct WolfLinkBoundsPairLocal {
    WolfLinkVec3BitsLocal mMin{};
    WolfLinkVec3BitsLocal mMax{};
};
BOTW_CHECK_SIZE(WolfLinkBoundsPairLocal, 0x18);

struct WolfLinkActorTypeNode {
    static const sead::RuntimeTypeInfo::Interface* get() {
        return sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10176c7cu>::get();
    }
};

f32 wolfLinkInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

void copyWolfLinkVec3Bits(WolfLinkVec3BitsLocal* dst, const void* src, s32 x_off, s32 y_off,
                          s32 z_off) {
    dst->x = detail::readField<u32>(src, x_off);
    dst->y = detail::readField<u32>(src, y_off);
    dst->z = detail::readField<u32>(src, z_off);
}

bool isWolfLinkChild(const ksys::act::ai::Ai* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

void failWolfLinkAttack(WolfLinkSeqAttack* self) {
    void* wolf = detail::readPtr(self, 0x34);
    botw::GuestLocal<be<u32>> code(3u);
    botw::abi::call<void>(0x024b8708u, wolf, detail::fieldPtr(wolf, 0x844), code.ptr());
    aiSetFailed(self);
}

void propagateTargetPos(ksys::act::ai::ActionBase* node, const WolfLinkVec3BitsLocal* target_pos) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10176d48u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf;
    setter_pmf->delta = static_cast<s16>(0);
    setter_pmf->index = static_cast<s16>(-1);
    setter_pmf->fn_or_vptr_off = 0x0299f8acu;

    while (node != nullptr) {
        if (node->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = node->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* child_item = node->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*setter_pmf);
                botw::abi::call<void>(0x0299fa6cu, child_item, target_pos, key.ptr(),
                                      pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x0299f8acu, &node->mParams, target_pos, key.ptr());
        if (node->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        node = node->vcallGetCurrentChild();
    }
}

f32 computeRequiredAngle(f32 t, f32 zero, f32 angle_min, f32 angle_max, f32 wrap_period) {
    f32 interp = angle_min;
    if (!(t < zero)) {
        if (angle_min > angle_max) {
            const f32 shifted = angle_max + wrap_period;
            interp = std::fmaf(shifted - angle_min, t, angle_min);
            if (!(interp < wrap_period))
                interp -= wrap_period;
        } else {
            interp = std::fmaf(angle_max - angle_min, t, angle_min);
        }
    } else {
        if (angle_max > angle_min) {
            const f32 shifted = angle_min + wrap_period;
            interp = -std::fmaf(angle_max - shifted, t, -shifted);
            if (!(interp < wrap_period))
                interp -= wrap_period;
        } else {
            interp = -std::fmaf(angle_max - angle_min, t, -angle_min);
        }
    }
    if (interp < angle_min)
        return angle_min;
    if (interp > angle_max)
        return angle_max;
    return interp;
}

} // namespace

bool WolfLinkSeqAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e394u, 0x1048e390u, 0x10176c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10176c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10176c4cu>>(type);
}

void WolfLinkSeqAttack::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    void* sub = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (sub == nullptr) {
        failWolfLinkAttack(this);
        return;
    }
    void* lock = detail::fieldPtr(sub, 0x198);
    botw::abi::call<void>(0x030bb668u, lock);
    const u8 sub_state = detail::readField<u8>(sub, 0x248);
    botw::abi::call<void>(0x030bb69cu, lock);
    if (sub_state == 3u) {
        failWolfLinkAttack(this);
        return;
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child == nullptr) {
        aiSetFailed(this);
        return;
    }

    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        if (isWolfLinkChild(this, 0x10176d3cu)) {
            botw::abi::call<void>(0x0299e834u, this);
            return;
        }
        bool should_fail = true;
        if (!isWolfLinkChild(this, 0x10176d54u)) {
            if (botw::abi::call<u32>(0x0378da88u,
                                     detail::fieldPtr(detail::readPtr(this, 0x34), 0x844)) != 0u) {
                should_fail = false;
            }
        }
        if (should_fail) {
            aiSetFailed(this);
            return;
        }
        if (isWolfLinkChild(this, 0x10176d2cu)) {
            if (detail::readField<u8>(detail::ptrOf(mPlayOnMissAI_s), 0) != 0u &&
                detail::readField<u8>(this, 0x38) == 0u) {
                botw::abi::call<void>(0x0299e8e0u, this);
                return;
            }
            aiSetFinished(this);
            return;
        }
        if (isWolfLinkChild(this, 0x10176d68u)) {
            botw::abi::call<void>(0x0299e834u, this);
            return;
        }
        if (isWolfLinkChild(this, 0x10176d34u)) {
            aiSetFailed(this);
            return;
        }
    }

    if (isWolfLinkChild(this, 0x10176d68u))
        return;

    const f32 zero = detail::readGlobal<f32>(0x10176d14u);
    const f32 one = detail::readGlobal<f32>(0x10176d18u);

    if (isWolfLinkChild(this, 0x10176d54u)) {
        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<WolfLinkVec3BitsLocal> actor_pos;
        copyWolfLinkVec3Bits(actor_pos.ptr(), actor, 0x204, 0x214, 0x224);
        botw::GuestLocal<WolfLinkVec3BitsLocal> actor_front;
        copyWolfLinkVec3Bits(actor_front.ptr(), actor, 0x200, 0x210, 0x220);

        void* wolf = detail::readPtr(this, 0x34);
        botw::GuestLocal<WolfLinkActorRefLocal> target_ref;
        target_ref->mFlag0 = 0u;
        target_ref->mVal4 = 0u;
        target_ref->mFlag8 = 0u;

        void* link = detail::fieldPtr(wolf, 0x844);
        if (detail::readField<s32>(link, 0x04) == -1) {
            botw::abi::call<void>(0x031f9dc0u, target_ref.ptr(), nullptr);
            aiSetFailed(this);
            botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            return;
        }

        void* base = detail::readPtr(link, 0x00);
        void* mgr = botw::abi::call<void*>(0x0378d87cu, base);
        void* linked = botw::abi::call<void*>(0x0378d8dcu, base, detail::readField<s32>(link, 0x04),
                                              detail::readField<u8>(link, 0x08));
        u32 bound = 0u;
        if (linked != nullptr) {
            const auto* actor_type = WolfLinkActorTypeNode::get();
            if (detail::vcallAt<u32>(linked, 0xe8, 0x0c, actor_type) == 0u)
                linked = nullptr;
            bound = botw::abi::call<u32>(0x031f9dc0u, target_ref.ptr(), linked);
        }
        if (mgr != nullptr)
            botw::abi::call<void>(0x030bb69cu, mgr);
        if (bound == 0u) {
            aiSetFailed(this);
            botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            return;
        }

        void* target_mtx = botw::abi::call<void*>(0x030e3a9cu, target_ref.ptr());
        botw::GuestLocal<WolfLinkVec3BitsLocal> target_pos;
        copyWolfLinkVec3Bits(target_pos.ptr(), target_mtx, 0x0c, 0x1c, 0x2c);

        botw::GuestLocal<WolfLinkBoundsPairLocal> bounds;
        botw::abi::call<void>(0x030e1e64u, target_ref.ptr(), &bounds->mMin, &bounds->mMax);
        propagateTargetPos(vcallGetCurrentChild(), target_pos.ptr());

        botw::GuestLocal<WolfLinkBoundsPairLocal> bounds_copy;
        bounds_copy->mMin.x = static_cast<u32>(bounds->mMin.x);
        bounds_copy->mMin.y = static_cast<u32>(bounds->mMin.y);
        bounds_copy->mMin.z = static_cast<u32>(bounds->mMin.z);
        bounds_copy->mMax.x = static_cast<u32>(bounds->mMax.x);
        bounds_copy->mMax.y = static_cast<u32>(bounds->mMax.y);
        bounds_copy->mMax.z = static_cast<u32>(bounds->mMax.z);

        botw::GuestLocal<WolfLinkVec3BitsLocal> nearest;
        botw::abi::call<void>(0x02b83d68u, nearest.ptr(), target_mtx, bounds_copy.ptr(),
                              actor_pos.ptr());

        const f32 actor_x = std::bit_cast<f32>(static_cast<u32>(actor_pos->x));
        const f32 actor_z = std::bit_cast<f32>(static_cast<u32>(actor_pos->z));
        const f32 near_x = std::bit_cast<f32>(static_cast<u32>(nearest->x));
        const f32 near_z = std::bit_cast<f32>(static_cast<u32>(nearest->z));
        const f32 dx = actor_x - near_x;
        const f32 dz = actor_z - near_z;
        const f32 sq_dist = std::fmaf(dx, dx, dz * dz);
        const f32 half = detail::readGlobal<f32>(0x10176d1cu);
        const f32 three = detail::readGlobal<f32>(0x10176d20u);
        const f32 inv_dist = (sq_dist > zero) ? wolfLinkInvSqrt(sq_dist, half, three) : zero;
        const f32 dist = inv_dist * sq_dist;
        const f32 dist_begin =
            detail::readField<f32>(detail::ptrOf(mDistBeginAttackAnimation_s), 0);

        if (dist > dist_begin) {
            void* sub_target = detail::vcallAt<void*>(detail::readPtr(this, 0x34), 0xe8, 0x16c);
            botw::abi::call<void>(0x034676b4u, sub_target, target_pos.ptr());
        } else {
            f32 dir_x = std::bit_cast<f32>(static_cast<u32>(target_pos->x)) - actor_x;
            f32 dir_y = zero;
            f32 dir_z = std::bit_cast<f32>(static_cast<u32>(target_pos->z)) - actor_z;
            const f32 dir_sq = std::fmaf(dir_x, dir_x, dir_z * dir_z);
            if (dir_sq > zero) {
                const f32 inv_dir = wolfLinkInvSqrt(dir_sq, half, three);
                dir_x *= inv_dir;
                dir_y *= inv_dir;
                dir_z *= inv_dir;
            }
            const f32 front_x = std::bit_cast<f32>(static_cast<u32>(actor_front->x));
            const f32 front_y = std::bit_cast<f32>(static_cast<u32>(actor_front->y));
            const f32 front_z = std::bit_cast<f32>(static_cast<u32>(actor_front->z));
            const f32 xy_dot = front_x * dir_x + front_y * dir_y;
            const f32 dot = std::fmaf(front_z, dir_z, xy_dot);

            const f32 t = one - (dist / dist_begin);
            const f32 angle_min =
                detail::readField<f32>(detail::ptrOf(mAngleReqBeginAttackAnimationMin_s), 0);
            const f32 angle_max =
                detail::readField<f32>(detail::ptrOf(mAngleReqBeginAttackAnimationMax_s), 0);
            const f32 wrap_period = detail::readGlobal<f32>(0x10176d24u);
            const f32 req_angle = computeRequiredAngle(t, zero, angle_min, angle_max, wrap_period);
            const f32 cos_limit = botw::abi::call<f32>(0x04210d48u, req_angle);
            if (!(dot < cos_limit))
                botw::abi::call<void>(0x0299e948u, this);
        }
        botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
    }

    if (isWolfLinkChild(this, 0x10176d2cu) && detail::readField<u8>(this, 0x38) == 0u &&
        botw::abi::call<u32>(0x02c19940u, detail::readPtr(this, 0x34)) != 0u) {
        detail::writeField<u8>(this, 0x38, 1u);
        if (detail::readField<u8>(detail::ptrOf(mChargeChainAttackOnHit_s), 0) != 0u) {
            void* wolf = detail::readPtr(this, 0x34);
            void* sub_info = detail::readPtr(detail::readPtr(wolf, 0x39c), 0x78);
            const u32 idx = (detail::readField<u32>(sub_info, 0x240) > 73u) ? 73u : 0u;
            void* entry =
                detail::readPtr(detail::readPtr(sub_info, 0x244), static_cast<s32>(idx * 4u));
            const f32 max_gauge = detail::readGlobal<f32>(0x10176d28u);
            const f32 range_min = detail::readField<f32>(entry, 0x19c);
            const f32 range_span = detail::readField<f32>(entry, 0x1ac) - range_min;
            const u16 wolf_flags = detail::readField<u16>(wolf, 0x1014);
            const u32 rand_val =
                botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
            const f32 unit_rand = std::bit_cast<f32>((rand_val >> 9) | 0x3f800000u) - one;
            f32 delta = std::fmaf(unit_rand, range_span, range_min);
            if ((wolf_flags & 0x1000u) != 0u)
                delta += detail::readField<f32>(entry, 0x3ec);
            f32 next_gauge = detail::readField<f32>(wolf, 0x1004) + delta;
            if (next_gauge < zero)
                next_gauge = zero;
            else if (next_gauge > max_gauge)
                next_gauge = max_gauge;
            detail::writeField<f32>(wolf, 0x1004, next_gauge);
        }
    }
}

void WolfLinkSeqAttack::loadParams_() {
    getStaticParam(&mDistBeginAttackAnimation_s, "DistBeginAttackAnimation");
    getStaticParam(&mAngleReqBeginAttackAnimationMin_s, "AngleReqBeginAttackAnimationMin");
    getStaticParam(&mAngleReqBeginAttackAnimationMax_s, "AngleReqBeginAttackAnimationMax");
    getStaticParam(&mPlayOnMissAI_s, "PlayOnMissAI");
    getStaticParam(&mChargeChainAttackOnHit_s, "ChargeChainAttackOnHit");
}

BOTW_EXPORT(0x0299fc00, &WolfLinkSeqAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0299e4f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0299e9b0, &WolfLinkSeqAttack::calc_);
BOTW_EXPORT(0x0299f5b0, &WolfLinkSeqAttack::loadParams_);

} // namespace uking::ai
