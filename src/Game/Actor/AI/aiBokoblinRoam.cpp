// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBokoblinRoam.h"
#include "Game/Actor/AI/aiGuest.h"
#include <bit>
#include <cmath>

namespace uking::ai {

namespace {

f32 invSqrtRoam(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    constexpr f32 kThree = 3.0f;
    constexpr f32 kHalf = 0.5f;
    return std::fmaf(-est * est, x, kThree) * (est * kHalf);
}

s32 rollPercent(sead::Random* rng) {
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    return static_cast<s32>((static_cast<u64>(r) * 100ull) >> 32u);
}

} // namespace

bool BokoblinRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b688u, 0x1048b684u, 0x100d5d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5d48u>>(type);
}

void BokoblinRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag84 = 0u;
    mFlag85 = 0u;

    const u32 free_min = static_cast<u32>(static_cast<s32>(*mFreeIntervalMin_s));
    const u32 free_max = static_cast<u32>(static_cast<s32>(*mFreeIntervalMax_s));
    const f32 free_t = static_cast<f32>(
        static_cast<s32>(randomU32(globalRandom(), free_max - free_min) + free_min));
    mFreeTimer0 = free_t;
    mFreeTimer1 = free_t;
    mFreeTimer2 = -1.0f;

    const u32 move_min = static_cast<u32>(static_cast<s32>(*mMoveIntervalMin_s));
    const u32 move_max = static_cast<u32>(static_cast<s32>(*mMoveIntervalMax_s));
    const f32 move_t = static_cast<f32>(
        static_cast<s32>(randomU32(globalRandom(), move_max - move_min) + move_min));
    mMoveTimer0 = move_t;
    mMoveTimer1 = move_t;
    mMoveTimer2 = -1.0f;

    const s32 sp_time = static_cast<s32>(*mSpAttackServiceTime_s);
    mSpAttackMin = sp_time;
    mSpAttackMax = sp_time;
    mSpAttackTimer = static_cast<f32>(sp_time);
    botw::abi::call<void>(0x0251dad8u, this);
}

void BokoblinRoam::calc_() {
    constexpr f32 kZero = 0.0f;
    constexpr f32 kNegOne = -1.0f;
    constexpr f32 kEpsilon = 1.1920928955078125e-07f;
    constexpr f32 kThree = 3.0f;
    constexpr f32 kTurnCosAngle = 1.0471975803375244f;
    constexpr f32 kRaycastDist = 5.0f;
    constexpr f32 kRaycastRadius = 0.5f;

    const u32 sp_ready = botw::abi::call<u32>(0x0251dca8u, this);
    bool can_sp_attack = false;
    if (sp_ready == 0u) {
        const u32 min_val = static_cast<u32>(static_cast<s32>(mSpAttackMin));
        const u32 max_val = static_cast<u32>(static_cast<s32>(mSpAttackMax));
        if (min_val == max_val) {
            mSpAttackTimer = static_cast<f32>(static_cast<s32>(min_val));
        } else {
            const u32 picked = randomU32(globalRandom(), max_val - min_val) + min_val;
            mSpAttackTimer = static_cast<f32>(static_cast<s32>(picked));
        }
    } else {
        botw::abi::call<void>(0x0379241cu, &mSpAttackTimer, kNegOne);
        can_sp_attack = static_cast<f32>(mSpAttackTimer) > kZero;
    }

    auto resetNoMoveTimer = [&]() {
        const f32 no_move_check = static_cast<f32>(static_cast<s32>(*mNoMoveTime_s));
        if (static_cast<f32>(mMoveTimer0) < no_move_check) {
            mFlag84 = 1u;
            const f32 no_move = static_cast<f32>(static_cast<s32>(*mNoMoveTime_s));
            mMoveTimer0 = no_move;
            mMoveTimer1 = no_move;
            mMoveTimer2 = kNegOne;
        }
    };

    auto isChildEnded = [&]() -> bool {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (virtualCall<s32>(child, 0x0cu, 4u) != 0)
            return true;
        return virtualCall<s32>(child, 0x0cu, 3u) != 0;
    };

    if (aiIsCurrentChildRaw(this, rodataStr<0x100d5e48u>("\xe5\x9b\x9e\xe8\xbb\xa2"))) {
        resetNoMoveTimer();
        if (isChildEnded())
            botw::abi::call<void>(0x0251e3dcu, this);
        return;
    }

    if (aiIsCurrentChildRaw(
            this, rodataStr<0x100d5e60u>("\xe6\x9a\x87\xe3\x81\xa4\xe3\x81\xb6\xe3\x81\x97"))) {
        botw::abi::call<void>(0x0251e488u, this);
        resetNoMoveTimer();
        if (isChildEnded())
            botw::abi::call<void>(0x0251dad8u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100d5e50u>("\xe7\xb4\xa2\xe6\x95\xb5"))) {
        resetNoMoveTimer();
        if (isChildEnded()) {
            const u32 free_min = static_cast<u32>(static_cast<s32>(*mFreeIntervalMin_s));
            const u32 free_max = static_cast<u32>(static_cast<s32>(*mFreeIntervalMax_s));
            const u32 picked = randomU32(globalRandom(), free_max - free_min) + free_min;
            const f32 free_t = static_cast<f32>(static_cast<s32>(picked));
            mFreeTimer0 = free_t;
            mFreeTimer1 = free_t;
            mFreeTimer2 = kNegOne;
            botw::abi::call<void>(0x0251dad8u, this);
        }
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100d5e58u>("\xe7\xa7\xbb\xe5\x8b\x95"))) {
        if (isChildEnded()) {
            void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
            if (sub != nullptr && (static_cast<u32>(fieldAt<be<u32>>(sub, 0x80u)) & 0x40u) != 0u) {
                botw::abi::call<void>(0x0251df7cu, this, 1u);
                return;
            }
            botw::abi::call<void>(0x0251e3dcu, this);
            return;
        }
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
        if (virtualCall<s32>(child, 0x0cu, 5u) != 0 &&
            botw::abi::call<s32>(0x0251e614u, this) != 0) {
            botw::abi::call<void>(0x0251e870u, this);
        }
        return;
    }

    botw::abi::call<void>(0x0251e488u, this);
    if (static_cast<u8>(mFlag84) == 0u)
        botw::abi::call<void>(0x037924b4u, &mFreeTimer0);

    const bool move_timer_active = static_cast<f32>(mMoveTimer0) > kEpsilon;
    bool special_mode = false;
    void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
    s32 check_res = 0;
    bool ran_check = false;
    if (sub != nullptr && (static_cast<u32>(fieldAt<be<u32>>(sub, 0x80u)) & 0x40u) != 0u) {
        void* comp = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x39cu));
        void* state = rawPtr(fieldAt<gptr<void>>(comp, 0x90u));
        if (state != nullptr && fieldAt<u8>(state, 0x5fcu) != 0u) {
            special_mode = true;
            check_res = botw::abi::call<s32>(0x0251df7cu, this, 0u);
            ran_check = true;
        }
    }
    if (!ran_check && move_timer_active) {
        check_res = botw::abi::call<s32>(0x0251df7cu, this, 0u);
        ran_check = true;
    }
    if (ran_check) {
        if (check_res == 0)
            return;
        if (!special_mode && can_sp_attack) {
            const f32 no_move = static_cast<f32>(static_cast<s32>(*mNoMoveTime_s));
            mMoveTimer0 = no_move;
            mMoveTimer1 = no_move;
            mMoveTimer2 = kNegOne;
            return;
        }
        botw::abi::call<void>(0x0251ea40u, this, check_res == 1 ? 1u : 0u);
        return;
    }

    if (static_cast<f32>(mFreeTimer0) > kEpsilon)
        return;

    const void* central = rawPtr(mCentralPos_d);
    f32 dx = std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(central, 0x00u)));
    f32 dy = std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(central, 0x04u)));
    f32 dz = std::bit_cast<f32>(static_cast<u32>(fieldAt<be<u32>>(central, 0x08u)));
    void* actor = rawPtr(mActor);
    dx -= static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u));
    dy -= static_cast<f32>(fieldAt<be<f32>>(actor, 0x214u));
    dz -= static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u));
    const f32 dist_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    f32 dist = dist_sq;
    if (dist_sq > kZero) {
        const f32 inv = invSqrtRoam(dist_sq);
        dist = dist_sq * inv;
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    if (static_cast<u8>(mFlag85) == 0u) {
        if (!can_sp_attack) {
            const f32 territory = static_cast<f32>(*mTerritory_s);
            const f32 turn_dist = (territory + territory) / kThree;
            if (dist > turn_dist) {
                void* actor_front_ptr = rawPtr(mActor);
                const f32 fx = static_cast<f32>(fieldAt<be<f32>>(actor_front_ptr, 0x200u));
                const f32 fy = static_cast<f32>(fieldAt<be<f32>>(actor_front_ptr, 0x210u));
                const f32 fz = static_cast<f32>(fieldAt<be<f32>>(actor_front_ptr, 0x220u));
                const f32 dot_xy = (fx * dx) + (fy * dy);
                const f32 dot = std::fmaf(fz, dz, dot_xy);
                const f32 cos_lim = botw::abi::call<f32>(0x04210d48u, kTurnCosAngle);
                if (dot < cos_lim) {
                    botw::abi::call<void>(0x0251ea40u, this, 1u);
                    return;
                }
            }

            if (rollPercent(globalRandom()) >= 20) {
                void* actor_ray = rawPtr(mActor);
                const f32 px = static_cast<f32>(fieldAt<be<f32>>(actor_ray, 0x204u));
                const f32 py = static_cast<f32>(fieldAt<be<f32>>(actor_ray, 0x214u));
                const f32 pz = static_cast<f32>(fieldAt<be<f32>>(actor_ray, 0x224u));
                const f32 fx = static_cast<f32>(fieldAt<be<f32>>(actor_ray, 0x200u));
                const f32 fy = static_cast<f32>(fieldAt<be<f32>>(actor_ray, 0x210u));
                const f32 fz = static_cast<f32>(fieldAt<be<f32>>(actor_ray, 0x220u));

                botw::GuestLocal<sead::Vector3f> pos_a{};
                pos_a->x = px;
                pos_a->y = py;
                pos_a->z = pz;
                botw::GuestLocal<sead::Vector3f> pos_b{};
                pos_b->x = px + fx * kRaycastDist;
                pos_b->y = py + fy * kRaycastDist;
                pos_b->z = pz + fz * kRaycastDist;

                if (botw::abi::call<u32>(0x02b678a8u, pos_a.ptr(), pos_b.ptr(), nullptr, nullptr,
                                         nullptr, kRaycastRadius) == 0u) {
                    if (rollPercent(globalRandom()) < static_cast<s32>(*mFreePer_s)) {
                        botw::abi::call<void>(0x0251f05cu, this);
                        return;
                    }
                    mFlag85 = 0u;
                    botw::abi::call<void>(0x0251e3dcu, this);
                    return;
                }
            }

            botw::abi::call<void>(0x0251ea40u, this, 0u);
            return;
        }
    }

    if (rollPercent(globalRandom()) < static_cast<s32>(*mFreePer_s)) {
        botw::abi::call<void>(0x0251f05cu, this);
        return;
    }
    mFlag85 = 0u;
    botw::abi::call<void>(0x0251e3dcu, this);
}

void BokoblinRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getStaticParam(&mTurnCheckDist_s, "TurnCheckDist");
    getStaticParam(&mTurnCheckHeight_s, "TurnCheckHeight");
}

BOTW_EXPORT(0x0251dae8, &BokoblinRoam::enter_);
BOTW_EXPORT(0x0251f1fc, &BokoblinRoam::calc_);
BOTW_EXPORT(0x02520604, &BokoblinRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025206c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0251fd30, &BokoblinRoam::loadParams_);

} // namespace uking::ai
