// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossApproachRoot.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "random/seadRandom.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

inline f32 siteBossApproachInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

inline void setChildVec3DynamicParam(SiteBossApproachRoot* self, void* value_ptr, u32 key_addr) {
    ksys::act::ai::ActionBase* child = self->vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf;
    setter_pmf->delta = 0;
    setter_pmf->index = -1;
    setter_pmf->fn_or_vptr_off = 0x028a926cu;
    child->setDynamicParamImpl<0x028a974cu>(value_ptr, key.ptr(), setter_pmf.ptr());
}

} // namespace

void SiteBossApproachRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 neg_one_bits = detail::readGlobal<u32>(0x10154430u);
    const u32 zero_bits = detail::readGlobal<u32>(0x10154434u);
    const u32 approach_time_bits = detail::readField<u32>(detail::ptrOf(mApproachTime_s), 0x0);

    detail::writeField<u8>(this, 0x40, 0u);
    detail::writeField<u32>(this, 0x60, 0u);
    detail::writeField<u32>(this, 0x5c, 0u);
    detail::writeField<u32>(this, 0x50, zero_bits);
    detail::writeField<u32>(this, 0x44, approach_time_bits);
    detail::writeField<u32>(this, 0x54, zero_bits);
    detail::writeField<u32>(this, 0x48, approach_time_bits);
    detail::writeField<u32>(this, 0x4c, neg_one_bits);
    detail::writeField<u32>(this, 0x58, neg_one_bits);

    for (u32 ray = 0; ray < 5u; ++ray) {
        const s32 handle_off = static_cast<s32>(0x64u + ray * 4u);
        void* handle = detail::readPtr(this, handle_off);
        if (handle != nullptr && botw::abi::call<s32>(0x034cc364u, handle) == 0)
            botw::abi::call<void>(0x034cc350u, handle);
        detail::writePtr(this, handle_off, nullptr);
    }

    for (u32 slot = 0; slot < 15u; ++slot) {
        std::memcpy(detail::fieldPtr(this, static_cast<s32>(0xb4u + slot * 12u)),
                    detail::globalPtr(0x10549dd0u), 12);
    }
    for (u32 slot = 0; slot < 15u; ++slot)
        detail::writeField<u32>(this, static_cast<s32>(0x168u + slot * 4u), neg_one_bits);

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<std::array<be<u32>, 3>> actor_pos;
    std::memcpy(&(*actor_pos)[0], detail::fieldPtr(actor, 0x204), 4);
    std::memcpy(&(*actor_pos)[1], detail::fieldPtr(actor, 0x214), 4);
    std::memcpy(&(*actor_pos)[2], detail::fieldPtr(actor, 0x224), 4);

    if (detail::readField<u8>(this, 0x41) != 0u) {
        for (u32 slot = 0; slot < 5u; ++slot) {
            std::memcpy(detail::fieldPtr(this, static_cast<s32>(0x78u + slot * 12u)),
                        actor_pos.ptr(), 12);
        }
    }
    detail::writeField<u8>(this, 0x41, 0u);

    botw::GuestLocal<std::array<be<f32>, 3>> goal_pos;
    std::memcpy(goal_pos.ptr(), detail::ptrOf(mTargetPos_d), 12);

    const f32 ax = std::bit_cast<f32>(static_cast<u32>((*actor_pos)[0]));
    const f32 ay = std::bit_cast<f32>(static_cast<u32>((*actor_pos)[1]));
    const f32 az = std::bit_cast<f32>(static_cast<u32>((*actor_pos)[2]));
    f32 dx = static_cast<f32>((*goal_pos)[0]) - ax;
    f32 dy = static_cast<f32>((*goal_pos)[1]) - ay;
    f32 dz = static_cast<f32>((*goal_pos)[2]) - az;
    const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    const f32 zero_thresh = detail::readGlobal<f32>(0x10154404u);
    const f32 half = detail::readGlobal<f32>(0x10154378u);

    f32 dist_or_sq = len_sq;
    if (len_sq > zero_thresh) {
        const f32 three = detail::readGlobal<f32>(0x10154438u);
        const f32 inv = siteBossApproachInvSqrt(len_sq, half, three);
        dx *= inv;
        dy *= inv;
        dz *= inv;
        dist_or_sq = len_sq * inv;
    }

    const f32 end_dist = detail::readField<f32>(detail::ptrOf(mEndDist_s), 0x0);
    if (!(dist_or_sq > end_dist)) {
        const f32 scale = (dist_or_sq - end_dist) * detail::readGlobal<f32>(0x1015443cu);
        (*goal_pos)[0] = ax + dx * scale;
        (*goal_pos)[1] = ay + dy * scale;
        (*goal_pos)[2] = az + dz * scale;

        if (botw::abi::call<u32>(0x02488020u) != 0u &&
            detail::readField<u8>(detail::ptrOf(mIsMoveSide_d), 0x0) == 0u) {
            botw::GuestLocal<sead::SafeString> link_key(
                sead::SafeString::fromGuestAddr(0x10154440u));
            if (botw::abi::call<u32>(0x02488de4u, actor, link_key.ptr()) != 1u) {
                if (botw::abi::call<u32>(0x02b67a70u, actor_pos.ptr(), goal_pos.ptr(), 0u, actor,
                                         nullptr, nullptr, nullptr, half) == 0u) {
                    setFinished();
                }
            }
        }
    }

    botw::abi::call<void>(0x028a7344u, this, goal_pos.ptr());
    std::memcpy(detail::fieldPtr(this, 0x1c4), goal_pos.ptr(), 12);
}

void SiteBossApproachRoot::calc_() {
    constexpr f32 kHalf = 0.5f;
    constexpr f32 kOne = 1.0f;
    constexpr f32 kThree = 3.0f;
    constexpr f32 kFour = 4.0f;
    constexpr f32 kNegOne = -1.0f;
    constexpr f32 kEps = std::bit_cast<f32>(0x34000000u);
    constexpr f32 kMinDistScale = std::bit_cast<f32>(0x3f4ccccdu);
    constexpr f32 kHeightOffset = std::bit_cast<f32>(0x3f99999au);
    constexpr f32 kSideWeight = std::bit_cast<f32>(0x3e19999au);
    constexpr f32 kFarWeight = std::bit_cast<f32>(0x3d4ccccdu);
    constexpr f32 kRayCooldown = 30.0f;

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<std::array<be<f32>, 3>> actor_pos;
    std::memcpy(&(*actor_pos)[0], detail::fieldPtr(actor, 0x204), 4);
    std::memcpy(&(*actor_pos)[1], detail::fieldPtr(actor, 0x214), 4);
    std::memcpy(&(*actor_pos)[2], detail::fieldPtr(actor, 0x224), 4);

    setChildVec3DynamicParam(this, detail::ptrOf(mTargetPos_d), 0x101544bcu);

    botw::GuestLocal<sead::SafeString> move_name(sead::SafeString::fromGuestAddr(0x101544b4u));
    const bool do_attack_move = botw::abi::call<u32>(0x037b82e8u, this, move_name.ptr()) != 0u &&
                                detail::readField<u8>(detail::ptrOf(mDoAttack_s), 0x0) != 0u;
    if (do_attack_move) {
        if (vcallSelf<u32, 0x114u>(this) != 0u)
            botw::abi::call<void>(0x028a79b0u, this);
    } else {
        botw::GuestLocal<sead::SafeString> attack_move_name(
            sead::SafeString::fromGuestAddr(0x101544c8u));
        if (botw::abi::call<u32>(0x037b82e8u, this, attack_move_name.ptr()) != 0u) {
            ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
            if (child->callVirtual<u32>(0x24u) != 0u) {
                setFailed();
                return;
            }
        }
    }

    bool has_pending_ray = false;
    for (u32 ray = 0; ray < 5u; ++ray) {
        if (detail::readPtr(this, static_cast<s32>(0x64u + ray * 4u)) != nullptr)
            has_pending_ray = true;
    }

    s32 step_result = 0;
    if (has_pending_ray) {
        detail::writeField<u8>(this, 0x40, 1u);
        for (u32 ray = 0; ray < 5u; ++ray) {
            const s32 handle_off = static_cast<s32>(0x64u + ray * 4u);
            void* handle = detail::readPtr(this, handle_off);
            if (handle == nullptr || detail::readField<s32>(handle, 0x50) != 1)
                continue;

            if (detail::readField<u8>(handle, 0x20) != 0u) {
                const u32 ring = detail::readField<u32>(this, 0x5c);
                const u32 hit_idx = ring * 5u + ray;
                const u32 hit_slot = (hit_idx < 15u) ? hit_idx : 0u;
                void* hit_pos = detail::fieldPtr(this, static_cast<s32>(0xb4u + hit_slot * 12u));
                botw::abi::call<void>(0x034c9f68u, handle, hit_pos);
            }

            const u32 ring = detail::readField<u32>(this, 0x5c);
            const u32 hit_idx = ring * 5u + ray;
            const u32 hit_slot = (hit_idx < 15u) ? hit_idx : 0u;
            const u32 origin_slot = (ring < 5u) ? ring : 0u;
            const f32 dist = botw::abi::call<f32>(
                0x03c6fd44u, detail::fieldPtr(this, static_cast<s32>(0xb4u + hit_slot * 12u)),
                detail::fieldPtr(this, static_cast<s32>(0x78u + origin_slot * 12u)));

            const u32 ring_after = detail::readField<u32>(this, 0x5c);
            const u32 dist_idx = ring_after * 5u + ray;
            const u32 dist_slot = (dist_idx < 15u) ? dist_idx : 0u;
            detail::writeField<f32>(this, static_cast<s32>(0x168u + dist_slot * 4u), dist);

            botw::abi::call<void>(0x034cc350u, detail::readPtr(this, handle_off));
            detail::writePtr(this, handle_off, nullptr);
        }

        step_result =
            botw::abi::call<s32>(0x028a7814u, this, detail::ptrOf(mTargetPos_d), actor_pos.ptr());
    } else {
        if (detail::readField<u8>(this, 0x40) != 0u) {
            detail::writeField<u8>(this, 0x40, 0u);

            botw::GuestLocal<std::array<be<u32>, 3>> chosen_pos;
            std::memcpy(chosen_pos.ptr(), detail::globalPtr(0x10549dd0u), 12);

            const f32 min_dist =
                detail::readField<f32>(detail::ptrOf(mCheckWallDist_s), 0x0) * kMinDistScale;
            std::array<f32, 5> weights{};
            s32 first_valid = -1;

            for (u32 ray = 0; ray < 5u; ++ray) {
                const u32 ring = detail::readField<u32>(this, 0x5c);
                const u32 idx = ring * 5u + ray;
                const u32 slot = (idx < 15u) ? idx : 0u;
                const f32 dist = detail::readField<f32>(this, static_cast<s32>(0x168u + slot * 4u));
                if (dist < min_dist) {
                    weights[ray] = 0.0f;
                    continue;
                }
                if (first_valid == -1)
                    first_valid = static_cast<s32>(ray);
                weights[ray] = dist;

                if (ray == 0u) {
                    if (botw::abi::call<u32>(0x02488020u) == 0u ||
                        detail::readField<u8>(detail::ptrOf(mIsMoveSide_d), 0x0) != 0u) {
                        weights[0] *= kHalf;
                    }
                } else if (ray <= 2u) {
                    if (botw::abi::call<u32>(0x02488020u) != 0u &&
                        detail::readField<u8>(detail::ptrOf(mIsMoveSide_d), 0x0) == 0u) {
                        weights[ray] *= kSideWeight;
                        if (detail::readField<u32>(this, 0x60) == ray)
                            weights[ray] *= kFour;
                    } else if (detail::readField<u32>(this, 0x60) != ray) {
                        weights[ray] *= kHalf;
                    }
                } else {
                    if (botw::abi::call<u32>(0x02488020u) != 0u)
                        weights[ray] *= kFarWeight;
                    else
                        weights[ray] *= kHalf;
                }
            }

            bool is_alt = false;
            if (first_valid != -1) {
                sead::Random* rng = detail::readGlobalPtr<sead::Random>(0x1046c948u);
                const f32 roll = std::bit_cast<f32>((rng->getU32() >> 9u) | 0x3f800000u) - kOne;
                const f32 threshold = roll * min_dist;
                f32 accum = 0.0f;
                s32 picked = first_valid;
                for (s32 ray = 4; ray >= 0; --ray) {
                    accum += weights[static_cast<std::size_t>(ray)];
                    if (accum > threshold) {
                        picked = ray;
                        break;
                    }
                }

                const u32 ring = detail::readField<u32>(this, 0x5c);
                const u32 hit_idx = ring * 5u + static_cast<u32>(picked);
                const u32 hit_slot = (hit_idx < 15u) ? hit_idx : 0u;
                std::memcpy(chosen_pos.ptr(),
                            detail::fieldPtr(this, static_cast<s32>(0xb4u + hit_slot * 12u)), 12);
                detail::writeField<u32>(this, 0x60, static_cast<u32>(picked));
                is_alt = botw::abi::call<u32>(0x02488020u) != 0u;
            } else {
                u32 ring = detail::readField<u32>(this, 0x5c);
                if (ring == 0u)
                    ring = 5u;
                const u32 origin_slot = ((ring - 1u) < 5u) ? (ring - 1u) : 0u;
                std::memcpy(chosen_pos.ptr(),
                            detail::fieldPtr(this, static_cast<s32>(0x78u + origin_slot * 12u)),
                            12);
                is_alt = botw::abi::call<u32>(0x02488020u) != 0u;
            }

            if (!is_alt) {
                const f32 dx = std::bit_cast<f32>(static_cast<u32>((*chosen_pos)[0])) -
                               static_cast<f32>((*actor_pos)[0]);
                const f32 dz = std::bit_cast<f32>(static_cast<u32>((*chosen_pos)[2])) -
                               static_cast<f32>((*actor_pos)[2]);
                const f32 end_dist = detail::readField<f32>(detail::ptrOf(mEndDist_s), 0x0);
                if (!(std::fmaf(dx, dx, dz * dz) > end_dist * end_dist)) {
                    std::memcpy(&(*chosen_pos)[0], &(*actor_pos)[0], 4);
                    std::memcpy(&(*chosen_pos)[2], &(*actor_pos)[2], 4);
                    (*chosen_pos)[1] =
                        std::bit_cast<u32>(static_cast<f32>((*actor_pos)[1]) - kHeightOffset);
                } else {
                    (*chosen_pos)[1] = std::bit_cast<u32>(
                        std::bit_cast<f32>(static_cast<u32>((*chosen_pos)[1])) - kHeightOffset);
                }
            } else {
                (*chosen_pos)[1] = std::bit_cast<u32>(
                    std::bit_cast<f32>(static_cast<u32>((*chosen_pos)[1])) - kHeightOffset);
            }

            const f32 target_y = detail::readField<f32>(detail::ptrOf(mTargetPos_d), 0x4);
            const f32 chosen_y = std::bit_cast<f32>(static_cast<u32>((*chosen_pos)[1]));
            if (std::fabs(target_y - chosen_y) > kOne)
                botw::abi::call<void>(0x02034490u, &(*chosen_pos)[1], target_y, kFarWeight);

            setChildVec3DynamicParam(this, chosen_pos.ptr(), 0x101544e0u);
            std::memcpy(detail::fieldPtr(this, 0x1c4), chosen_pos.ptr(), 12);
        }

        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x50));
        if (!(detail::readField<f32>(this, 0x50) > kEps)) {
            bool all_allocated = true;
            for (u32 ray = 0; ray < 5u; ++ray) {
                botw::GuestLocal<u32> ray_kind(15u);
                void* ray_ctx = botw::abi::call<void*>(0x02b6768cu, detail::ptrOf(mActor), 0u);
                void* req = botw::abi::call<void*>(0x034cc2f8u, ray_ctx, ray_kind.ptr());
                detail::writePtr(this, static_cast<s32>(0x64u + ray * 4u), req);
                if (req == nullptr)
                    all_allocated = false;
            }
            if (all_allocated) {
                u32 next_ring = detail::readField<u32>(this, 0x5c) + 1u;
                if (next_ring >= 3u)
                    next_ring = 0u;
                detail::writeField<u32>(this, 0x5c, next_ring);

                void* target_pos = detail::ptrOf(mTargetPos_d);
                botw::GuestLocal<std::array<be<f32>, 3>> dir;
                (*dir)[0] =
                    detail::readField<f32>(target_pos, 0x0) - static_cast<f32>((*actor_pos)[0]);
                (*dir)[1] =
                    detail::readField<f32>(target_pos, 0x4) - static_cast<f32>((*actor_pos)[1]);
                (*dir)[2] =
                    detail::readField<f32>(target_pos, 0x8) - static_cast<f32>((*actor_pos)[2]);

                const f32 dx = static_cast<f32>((*dir)[0]);
                const f32 dy = static_cast<f32>((*dir)[1]);
                const f32 dz = static_cast<f32>((*dir)[2]);
                const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                if (len_sq > 0.0f) {
                    const f32 inv = siteBossApproachInvSqrt(len_sq, kHalf, kThree);
                    (*dir)[0] = dx * inv;
                    (*dir)[1] = dy * inv;
                    (*dir)[2] = dz * inv;
                }

                botw::abi::call<void>(0x028a7a84u, this, dir.ptr());
                detail::writeField<f32>(this, 0x50, kRayCooldown);
                detail::writeField<f32>(this, 0x54, kRayCooldown);
                detail::writeField<f32>(this, 0x58, kNegOne);
            }
        }

        step_result =
            botw::abi::call<s32>(0x028a7814u, this, detail::ptrOf(mTargetPos_d), actor_pos.ptr());
    }

    if (step_result < 0) {
        setFinished();
        return;
    }
    if (step_result == 1) {
        setFailed();
        return;
    }
    if (step_result > 1) {
        botw::GuestLocal<sead::SafeString> post_move_name(
            sead::SafeString::fromGuestAddr(0x101544b4u));
        if (botw::abi::call<u32>(0x037b82e8u, this, post_move_name.ptr()) != 0u &&
            detail::readField<u8>(detail::ptrOf(mDoAttack_s), 0x0) != 0u) {
            botw::abi::call<void>(0x028a79b0u, this);
        }
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x44));
    if (!(detail::readField<f32>(this, 0x44) > kEps))
        setFailed();
}

void SiteBossApproachRoot::loadParams_() {
    getStaticParam(&mCheckWallDist_s, "CheckWallDist");
    getStaticParam(&mApproachTime_s, "ApproachTime");
    getStaticParam(&mEndDist_s, "EndDist");
    getStaticParam(&mEndFarDist_s, "EndFarDist");
    getStaticParam(&mAttackStartDist_s, "AttackStartDist");
    getStaticParam(&mDoAttack_s, "DoAttack");
    getDynamicParam(&mIsMoveSide_d, "IsMoveSide");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossApproachRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da9cu, 0x1048da98u, 0x101543a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10154394u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10154384u>>(type);
}

bool SiteBossApproachRoot::isChangeable() const { return true; }

BOTW_EXPORT(0x028a7424, &SiteBossApproachRoot::enter_);
BOTW_EXPORT(0x028a7d2c, &SiteBossApproachRoot::calc_);
BOTW_EXPORT(0x028a8b64, &SiteBossApproachRoot::loadParams_);

BOTW_EXPORT(0x028a9898, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a98e0, &SiteBossApproachRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028a999c, &SiteBossApproachRoot::isChangeable);

} // namespace uking::ai
