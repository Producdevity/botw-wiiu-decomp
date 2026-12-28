// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiAnimalEscapeAI.h"

#include <array>
#include <bit>
#include <cmath>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr u32 kChildName9d38Addr = 0x100c9d38u;
constexpr u32 kChildName9d40Addr = 0x100c9d40u;
constexpr u32 kChildName9d5cAddr = 0x100c9d5cu;
constexpr u32 kTargetPosKey9d50Addr = 0x100c9d50u;

u32 isAnimalEscapeChild(const AnimalEscapeAI* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr());
}

f32 invSqrtAnimalEscape(f32 x, f32 three, f32 half) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

[[maybe_unused]] f32 readOrInitNavNan() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x10485d38u);
    auto* slot = botw::guest_to_host<be<u32>>(0x10486b1cu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *slot = 0x7fc00000u;
    }
    return *botw::guest_to_host<be<f32>>(0x10486b1cu);
#else
    return std::numeric_limits<f32>::quiet_NaN();
#endif
}

} // namespace

void AnimalEscapeAI::loadParams_() {
    botw::abi::call<void>(0x024da454u, this); // uking::ai::AnimalRndMove::loadParams_
    getStaticParam(&mNumTimesAllowStuck_s, "NumTimesAllowStuck");
    getStaticParam(&mContinueDistance_s, "ContinueDistance");
    getStaticParam(&mShouldEscapeDistance_s, "ShouldEscapeDistance");
    getStaticParam(&mShouldEscapeDistanceRand_s, "ShouldEscapeDistanceRand");
    getStaticParam(&mPenaltyScale_s, "PenaltyScale");
    getStaticParam(&mNavMeshRadiusScale_s, "NavMeshRadiusScale");
    getStaticParam(&mFramesStuckOnTerrainAction_s, "FramesStuckOnTerrainAction");
    getStaticParam(&mIsSendGoalPos_s, "IsSendGoalPos");
    getStaticParam(&mIsUseBeforeAction_s, "IsUseBeforeAction");
    getStaticParam(&mIsDynamicallyOffsetNavChar_s, "IsDynamicallyOffsetNavChar");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool AnimalEscapeAI::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024da3ecu, this, heap);
}

void AnimalEscapeAI::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024da3f4u, this, params);
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (nav == nullptr) {
        aiSetFailed(this);
        return;
    }

    mTimerC8 = -1.0f;
    mTimerC4 = 120.0f;
    mTimerC0 = 120.0f;
    mSavedNavOffset.x = 0.0f;
    mSavedNavOffset.y = 0.0f;
    mSavedNavOffset.z = 0.0f;
    mTimerB8 = 150.0f;
    mTimerB4 = 150.0f;
    mStuckCount = 0;

    const f32 dist_rand = *rawPtr(mShouldEscapeDistanceRand_s);
    const f32 rnd = randomF32(globalRandom());
    const f32 base_dist = *rawPtr(mShouldEscapeDistance_s);
    mEscapeDistance = std::fmaf(rnd, dist_rand, base_dist);

    void* actor = rawPtr(mActor);
    mStartPos.x = fieldAt<be<f32>>(actor, 0x204u);
    mStartPos.y = fieldAt<be<f32>>(actor, 0x214u);
    mStartPos.z = fieldAt<be<f32>>(actor, 0x224u);
    mFlagD4 = 1u;

    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(0x030bb668u, lock);
    mSavedNavOffset.x = fieldAt<be<f32>>(nav, 0x238u);
    mSavedNavOffset.y = fieldAt<be<f32>>(nav, 0x23cu);
    mSavedNavOffset.z = fieldAt<be<f32>>(nav, 0x240u);
    botw::abi::call<void>(0x030bb69cu, lock);

    const f32 penalty = *rawPtr(mPenaltyScale_s);
    if (std::isfinite(penalty)) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x264u) = penalty;
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x20u;
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::abi::call<void>(0x024d1ad0u, this);
    mSavedNavRadius = fieldAt<be<f32>>(nav, 0x260u);

    const f32 radius_scale = *rawPtr(mNavMeshRadiusScale_s);
    if (std::isfinite(radius_scale) &&
        static_cast<f32>(fieldAt<be<f32>>(nav, 0x260u)) != radius_scale) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x260u) = radius_scale;
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x10u;
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::abi::call<void>(0x030bb668u, lock);
    {
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = (static_cast<u32>(flags) | 0x00010000u) & 0xffdfefffu;
    }
    fieldAt<u8>(nav, 0x248u) = 0u;
    const f32 nan1 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x15cu) = nan1;
    fieldAt<be<f32>>(nav, 0x160u) = nan1;
    fieldAt<be<f32>>(nav, 0x164u) = nan1;
    const f32 nan2 = readOrInitNavNan();
    fieldAt<be<f32>>(nav, 0x1f0u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x168u) = nan2;
    fieldAt<be<f32>>(nav, 0x1f4u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x16cu) = nan2;
    fieldAt<be<f32>>(nav, 0x1f8u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x170u) = nan2;
    fieldAt<u8>(nav, 0x197u) = 0u;
    fieldAt<be<f32>>(nav, 0x280u) = 0.0f;
    botw::abi::call<void>(0x030bb69cu, lock);

    botw::abi::call<void>(0x03467784u, nav, 0.0f);

    if (static_cast<bool>(*rawPtr(mIsUseBeforeAction_s)))
        virtualCall<void>(this, 0x0cu, 35u);
    else
        botw::abi::call<void>(0x024d1cacu, this);

    if (botw::abi::call<u32>(0x024db228u, this, &mStartPos) != 0u)
        botw::abi::call<void>(0x024d1fd8u, this);
    else
        virtualCall<void>(this, 0x0cu, 33u, 0u);
}

void AnimalEscapeAI::calc_() {
    if (detail::readField<u8>(detail::ptrOf(mIsUseTerritory_a), 0) == 0u)
        detail::writeField<u8>(this, 0x58, 0u);

    botw::abi::call<void>(0x024da44cu, this);
    void* nav = virtualCall<void*>(detail::ptrOf(mActor), 0xe8u, 44u);
    if (nav == nullptr)
        return;

    const u32 zero_bits = detail::readGlobal<u32>(0x100c9ca8u);
    const f32 zero_f = detail::readGlobal<f32>(0x100c9ca8u);
    const u32 neg_one_bits = detail::readGlobal<u32>(0x100c9cb4u);
    const f32 neg_one_f = detail::readGlobal<f32>(0x100c9cb4u);
    const f32 timer_thresh = detail::readGlobal<f32>(0x100c9d34u);

    if (isAnimalEscapeChild(this, kChildName9d40Addr) != 1u) {
        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<std::array<u32, 3>> actor_pos;
        detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
        detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
        detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
        if (botw::abi::call<u32>(0x024db228u, this, actor_pos.ptr()) != 0u) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xc0));
            if (!(detail::readField<f32>(this, 0xc0) > timer_thresh)) {
                const u32 reset_bits = detail::readGlobal<u32>(0x100c9cacu);
                detail::writeField<u32>(this, 0xc8, zero_bits);
                detail::writeField<u32>(this, 0xc4, reset_bits);
                detail::writeField<u32>(this, 0xc0, reset_bits);
                botw::abi::call<void>(0x024d2474u, this);
            }
        } else {
            const u32 reset_bits = detail::readGlobal<u32>(0x100c9cd4u);
            detail::writeField<u32>(this, 0xc8, neg_one_bits);
            detail::writeField<u32>(this, 0xc4, reset_bits);
            detail::writeField<u32>(this, 0xc0, reset_bits);
        }
    }

    const bool should_decay = isAnimalEscapeChild(this, kChildName9d5cAddr) == 0u &&
                              isAnimalEscapeChild(this, kChildName9d40Addr) == 0u;
    const u32 decay_reset_bits = detail::readGlobal<u32>(0x100c9cb0u);
    if (should_decay) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xb4));
        if (!(detail::readField<f32>(this, 0xb4) > timer_thresh)) {
            detail::writeField<u32>(this, 0xb4, decay_reset_bits);
            detail::writeField<u32>(this, 0xb8, decay_reset_bits);
            const s32 next_stuck = static_cast<s32>(detail::readField<u32>(this, 0xd0) - 1u);
            detail::writeField<s32>(this, 0xd0, next_stuck < 0 ? 0 : next_stuck);
        }
    }

    const u32 has_path = vcallSelf<u32, 0x11cu>(this);
    u32 in_range = 0u;
    if (has_path != 0u)
        in_range = botw::abi::call<u32>(0x024db228u, this, detail::fieldPtr(nav, 0x15c));

    bool do_update = true;
    if (has_path != 0u && in_range == 0u) {
        if (isAnimalEscapeChild(this, kChildName9d38Addr) == 0u ||
            botw::abi::call<u32>(0x024daf98u, this) == 0u) {
            do_update = false;
        }
    }

    if (do_update) {
        if ((detail::readField<u32>(nav, 0x1d4) & 0x00041000u) == 0u) {
            if (in_range != 0u && (static_cast<s32>(detail::readField<u32>(this, 0x54)) % 2) == 1) {
                botw::abi::call<void>(0x024d1fd8u, this);
                botw::abi::call<void>(0x024d1ad0u, this);
            } else {
                vcallSelf<void, 0x114u>(this, 0u);
                botw::abi::call<void>(0x024d1ad0u, this);
            }
        } else {
            botw::abi::call<void>(0x024d1ad0u, this);
        }
    } else {
        detail::writeField<u32>(this, 0x54, 0u);
        botw::abi::call<void>(0x024d1ad0u, this);
    }

    if (isAnimalEscapeChild(this, kChildName9d38Addr) != 0u) {
        void* actor = detail::ptrOf(mActor);
        const f32 ax = detail::readField<f32>(actor, 0x204);
        const f32 az = detail::readField<f32>(actor, 0x224);
        void* target_pos = detail::ptrOf(mTargetPos_d);
        const f32 tx = detail::readField<f32>(target_pos, 0x0);
        const f32 tz = detail::readField<f32>(target_pos, 0x8);
        const f32 dx_t = ax - tx;
        const f32 dz_t = az - tz;
        const f32 sq_t = std::fmaf(dx_t, dx_t, dz_t * dz_t);
        const f32 half = detail::readGlobal<f32>(0x100c9cb8u);
        const f32 three = detail::readGlobal<f32>(0x100c9cbcu);
        const f32 dist_t =
            (sq_t > zero_f) ? (sq_t * invSqrtAnimalEscape(sq_t, three, half)) : (zero_f * sq_t);

        const f32 dx_s = ax - detail::readField<f32>(this, 0x8c);
        const f32 dz_s = az - detail::readField<f32>(this, 0x94);
        const f32 sq_s = std::fmaf(dx_s, dx_s, dz_s * dz_s);
        const f32 dist_s =
            (sq_s > zero_f) ? (sq_s * invSqrtAnimalEscape(sq_s, three, half)) : (zero_f * sq_s);

        const f32 cont_dist = detail::readField<f32>(detail::ptrOf(mContinueDistance_s), 0x0);
        if (!(dist_t < cont_dist) && !(dist_s < detail::readField<f32>(this, 0xcc))) {
            aiSetFinished(this);
            return;
        }

        bool trigger_escape = false;
        if (isAnimalEscapeChild(this, kChildName9d5cAddr) != 0u) {
            void* flag_50 = detail::readPtr(this, 0x50);
            if (flag_50 != nullptr && detail::readField<u8>(flag_50, 0x0) != 0u) {
                f32 cur_val = neg_one_f;
                void* val_4c = detail::readPtr(this, 0x4c);
                if (val_4c != nullptr)
                    cur_val = detail::readField<f32>(val_4c, 0x0);
                const f32 frame_thresh =
                    detail::readField<f32>(detail::ptrOf(mFramesStuckOnTerrainAction_s), 0x0);
                if (cur_val > frame_thresh)
                    trigger_escape = true;
            }
        }
        if (trigger_escape) {
            detail::writeField<u32>(this, 0xb4, decay_reset_bits);
            detail::writeField<u32>(this, 0xb8, decay_reset_bits);
            botw::abi::call<void>(0x024d2484u, this);
            return;
        }
    }

    if (detail::readField<u8>(detail::ptrOf(mIsSendGoalPos_s), 0x0) != 0u && has_path != 0u) {
        void* lock = detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, lock);
        botw::GuestLocal<std::array<u32, 3>> goal_pos;
        detail::writeField<u32>(goal_pos.ptr(), 0x0, detail::readField<u32>(nav, 0x15c));
        detail::writeField<u32>(goal_pos.ptr(), 0x4, detail::readField<u32>(nav, 0x160));
        detail::writeField<u32>(goal_pos.ptr(), 0x8, detail::readField<u32>(nav, 0x164));
        botw::abi::call<void>(0x030bb69cu, lock);

        ksys::act::ai::ActionBase* target_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> key(
            sead::SafeString::fromGuestAddr(kTargetPosKey9d50Addr));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x024d4358u;
        target_child->setDynamicParamImpl<0x024d46a8u>(goal_pos.ptr(), key.ptr(), setter.ptr());
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child == nullptr) {
        aiSetFailed(this);
        return;
    }

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        aiIsChildChangeable(child);
        return;
    }

    if (vcallSelf<u32, 0x12cu>(this) != 0u) {
        if (botw::abi::call<u32>(0x024d2bacu, this) != 0u)
            return;
        botw::abi::call<void>(0x024d1cacu, this);
        return;
    }
    if (isAnimalEscapeChild(this, kChildName9d38Addr) != 0u) {
        if (static_cast<s32>(detail::readField<u32>(this, 0x54)) > 4) {
            botw::abi::call<void>(0x024d2484u, this);
            return;
        }
        if (has_path == 0u && (detail::readField<u32>(nav, 0x1d4) & 0x00041000u) == 0u)
            vcallSelf<void, 0x114u>(this, 0u);
        botw::abi::call<void>(0x024d1cacu, this);
        return;
    }
    if (isAnimalEscapeChild(this, kChildName9d5cAddr) != 0u) {
        detail::writeField<u8>(detail::readPtr(this, 0x50), 0x0, 0u);
        detail::writeField<u32>(detail::readPtr(this, 0x4c), 0x0, zero_bits);
        if (aiIsChildFinished(child))
            detail::writeField<u32>(this, 0x54, 0u);
        const s32 allow_stuck =
            static_cast<s32>(detail::readField<u32>(detail::ptrOf(mNumTimesAllowStuck_s), 0x0));
        if (allow_stuck >= 0) {
            const s32 next_stuck = static_cast<s32>(detail::readField<u32>(this, 0xd0) + 1u);
            detail::writeField<s32>(this, 0xd0, next_stuck);
            const s32 allow_stuck_after =
                static_cast<s32>(detail::readField<u32>(detail::ptrOf(mNumTimesAllowStuck_s), 0x0));
            if (next_stuck >= allow_stuck_after) {
                botw::abi::call<void>(0x024d2474u, this);
                return;
            }
        }
        botw::abi::call<void>(0x024d1cacu, this);
        return;
    }
    if (isAnimalEscapeChild(this, kChildName9d40Addr) != 0u) {
        if (aiIsChildFinished(child)) {
            aiSetFinished(this);
            return;
        }
        aiSetFailed(this);
    }
}

void AnimalEscapeAI::leave_() {
    botw::abi::call<void>(0x024da450u, this);
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (nav == nullptr)
        return;

    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(0x030bb668u, lock);
    fieldAt<be<f32>>(nav, 0x264u) = 1.0f;
    {
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x20u;
    }
    botw::abi::call<void>(0x030bb69cu, lock);

    const f32 ox = mSavedNavOffset.x;
    const f32 oy = mSavedNavOffset.y;
    const f32 oz = mSavedNavOffset.z;
    if (ox == ox && oy == oy && oz == oz) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x238u) = mSavedNavOffset.x;
        fieldAt<be<f32>>(nav, 0x23cu) = mSavedNavOffset.y;
        fieldAt<be<f32>>(nav, 0x240u) = mSavedNavOffset.z;
        botw::abi::call<void>(0x030bb69cu, lock);
    }

    const f32 saved_radius = mSavedNavRadius;
    if (std::isfinite(saved_radius) &&
        static_cast<f32>(fieldAt<be<f32>>(nav, 0x260u)) != saved_radius) {
        botw::abi::call<void>(0x030bb668u, lock);
        fieldAt<be<f32>>(nav, 0x260u) = saved_radius;
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = static_cast<u32>(flags) | 0x10u;
        botw::abi::call<void>(0x030bb69cu, lock);
    }
}

bool AnimalEscapeAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2a8u, 0x1048b2a4u, 0x100c9c98u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2a0u, 0x1048b29cu, 0x100c9c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c9c78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c9c68u>>(type);
}

BOTW_EXPORT(0x024d3aac, &AnimalEscapeAI::loadParams_);

BOTW_EXPORT(0x024d1a78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024da398u>);
BOTW_EXPORT(0x024d1acc, &AnimalEscapeAI::init_);
BOTW_EXPORT(0x024d2088, &AnimalEscapeAI::enter_);
BOTW_EXPORT(0x024d3050, &AnimalEscapeAI::calc_);
BOTW_EXPORT(0x024d395c, &AnimalEscapeAI::leave_);
BOTW_EXPORT(0x024d47f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024d483c, &AnimalEscapeAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
