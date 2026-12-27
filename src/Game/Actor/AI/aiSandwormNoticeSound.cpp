// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormNoticeSound.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include <array>
#include <bit>
#include <cmath>

namespace uking::ai {

namespace {

f32 invSqrtSandworm(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    constexpr f32 kThree = 3.0f;
    constexpr f32 kHalf = 0.5f;
    return std::fmaf(-est * est, x, kThree) * (est * kHalf);
}

void copyRawVec3At(void* dst, u32 dst_off, const void* src, u32 x_off, u32 y_off, u32 z_off) {
    fieldAt<be<u32>>(dst, dst_off) = static_cast<u32>(fieldAt<be<u32>>(src, x_off));
    fieldAt<be<u32>>(dst, dst_off + 0x04u) = static_cast<u32>(fieldAt<be<u32>>(src, y_off));
    fieldAt<be<u32>>(dst, dst_off + 0x08u) = static_cast<u32>(fieldAt<be<u32>>(src, z_off));
}

} // namespace

SandwormNoticeSound* SandwormNoticeSound::construct(SandwormNoticeSound* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SandwormNoticeSound*>(kOperatorNew, 0x74u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1014d910u);
    for (u32 off = 0x20u; off <= 0x30u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    const f32 zero_val = static_cast<f32>(botw::global_at<be<f32>, 0x1014d7c4u>());
    fieldAt<be<f32>>(self, 0x34u) = zero_val;
    fieldAt<be<f32>>(self, 0x38u) = zero_val;
    fieldAt<be<f32>>(self, 0x3cu) = zero_val;
    fieldAt<u8>(self, 0x40u) = 0u;
    fieldAt<u8>(self, 0x41u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x68u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool SandwormNoticeSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d864u, 0x1048d860u, 0x1014d7a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014d794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014d784u>>(type);
}

bool SandwormNoticeSound::init_(sead::Heap* heap) { return true; }

void SandwormNoticeSound::calc_() {
    constexpr f32 kZero = 0.0f;
    constexpr u32 kTargetPosKeyAddr = 0x1014d890u;
    constexpr u32 kSetTargetPosVarAddr = 0x02887224u;
    constexpr u32 kSetTargetPosDynAddr = 0x02887704u;
    const char* kTurnName =
        rodataStr<0x1014d8a8u>("\xe6\x8c\xaf\xe3\x82\x8a\xe5\x90\x91\xe3\x81\x8d");
    const char* kMoveName = rodataStr<0x1014d870u>("\xe7\xa7\xbb\xe5\x8b\x95");
    const char* kAttackName = rodataStr<0x1014d878u>("\xe6\x94\xbb\xe6\x92\x83");
    const char* kPostAttackName =
        rodataStr<0x1014d880u>("\xe6\x94\xbb\xe6\x92\x83\xe5\xbe\x8c\xe5\xa7\x8b\xe6\x9c\xab");
    const char* kLostName = rodataStr<0x1014d89cu>("\xe8\xa6\x8b\xe5\xa4\xb1\xe3\x81\x84");

    botw::abi::call<void>(0x02885a4cu, this);
    if (virtualCall<s32>(this, 0x0cu, 4u) != 0)
        return;
    if (virtualCall<s32>(this, 0x0cu, 3u) != 0)
        return;

    auto* cur_child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    const bool child_ended =
        virtualCall<s32>(cur_child, 0x0cu, 4u) != 0 || virtualCall<s32>(cur_child, 0x0cu, 3u) != 0;

    if (child_ended) {
        if (aiIsCurrentChildRaw(this, kTurnName)) {
            botw::abi::call<void>(0x02885c6cu, this);
            return;
        }
        if (aiIsCurrentChildRaw(this, kMoveName)) {
            if (virtualCall<s32>(cur_child, 0x0cu, 4u) != 0) {
                botw::abi::call<void>(0x02885d28u, this);
                return;
            }
            aiSetFailed(this);
            return;
        }
        if (aiIsCurrentChildRaw(this, kAttackName)) {
            botw::abi::call<void>(0x02885e6cu, this);
            return;
        }
        if (aiIsCurrentChildRaw(this, kPostAttackName)) {
            void* handle_slot = botw::abi::call<void*>(0x0294e3b8u, rawPtr(mActor));
            if (handle_slot != nullptr && botw::abi::call<s32>(0x0378da88u, handle_slot) != 0) {
                botw::GuestLocal<std::array<u8, 0x0cu>> link_buf{};
                const s32 handle_id = static_cast<s32>(fieldAt<be<s32>>(handle_slot, 0x04u));
                if (handle_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, link_buf.ptr(), nullptr);
                    aiSetFinished(this);
                    botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
                    return;
                }

                void* lock = botw::abi::call<void*>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(handle_slot, 0x00u)));
                const u8 extra = fieldAt<u8>(handle_slot, 0x08u);
                void* target = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(handle_slot, 0x00u)),
                    static_cast<u32>(fieldAt<be<u32>>(handle_slot, 0x04u)), extra);
                u32 acquired = 0u;
                if (target != nullptr) {
                    if (static_cast<s32>(botw::global_at<be<s32>, 0x10485cd8u>()) == 0) {
                        botw::global_at<be<s32>, 0x10485cd8u>() = 1;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014d7b4u;
                    }
                    if (virtualCall<s32>(target, 0xe8u, 0u,
                                         ptrFromGuest<const void>(0x10485cdcu)) == 0) {
                        target = nullptr;
                    }
                    acquired = botw::abi::call<u32>(0x031f9dc0u, link_buf.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
                if (acquired != 0u) {
                    const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, link_buf.ptr());
                    botw::GuestLocal<sead::Vector3f> target_pos{};
                    copyRawVec3At(target_pos.ptr(), 0x00u, mtx, 0x0cu, 0x1cu, 0x2cu);
                    if (botw::abi::call<s32>(0x02885f14u, this, target_pos.ptr()) != 0) {
                        botw::abi::call<void>(0x0294e288u, rawPtr(mActor));
                        aiSetFailed(this);
                        botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
                        return;
                    }
                }
                aiSetFinished(this);
                botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
                return;
            }
        }
        aiSetFailed(this);
        return;
    }

    auto propagateTargetPos = [&](ksys::act::ai::ActionBase* node, void* pos_ptr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(kTargetPosKeyAddr));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter(
            ksys::act::ai::GhsPmf{0, -1, kSetTargetPosVarAddr});
        node->setDynamicParamImpl<kSetTargetPosDynAddr>(pos_ptr, key.ptr(), setter.ptr());
    };

    const bool is_moving_flagged =
        aiIsCurrentChildRaw(this, kMoveName) && fieldAt<u8>(this, 0x41u) != 0u;

    if (is_moving_flagged) {
        if (botw::abi::call<s32>(0x02885f68u, this, reinterpret_cast<u8*>(this) + 0x68u) == 0)
            return;
        if (botw::abi::call<s32>(0x02885f78u, this, rawPtr(mTargetPos_d)) != 0) {
            botw::abi::call<void>(0x02886044u, this);
            return;
        }

        const void* actor = rawPtr(mActor);
        const void* target_pos = rawPtr(mTargetPos_d);
        const f32 ax = static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u));
        const f32 az = static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u));
        const f32 old_dx = ax - static_cast<f32>(fieldAt<be<f32>>(this, 0x50u));
        const f32 old_dz = az - static_cast<f32>(fieldAt<be<f32>>(this, 0x58u));
        const f32 new_dx = ax - static_cast<f32>(fieldAt<be<f32>>(target_pos, 0x00u));
        const f32 new_dz = az - static_cast<f32>(fieldAt<be<f32>>(target_pos, 0x08u));
        const f32 old_sq = std::fmaf(old_dx, old_dx, old_dz * old_dz);
        const f32 new_sq = std::fmaf(new_dx, new_dx, new_dz * new_dz);

        if (old_sq > new_sq) {
            copyRawVec3At(this, 0x50u, target_pos, 0x00u, 0x04u, 0x08u);
        } else if (fieldAt<u8>(this, 0x40u) == 0u) {
            copyRawVec3At(this, 0x50u, target_pos, 0x00u, 0x04u, 0x08u);
            const f32 dx = ax - static_cast<f32>(fieldAt<be<f32>>(target_pos, 0x00u));
            const f32 dz = az - static_cast<f32>(fieldAt<be<f32>>(target_pos, 0x08u));
            const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
            f32 inv = kZero;
            if (dist_sq > kZero)
                inv = invSqrtSandworm(dist_sq);
            const f32 dist = inv * dist_sq;
            if (dist < static_cast<f32>(*mTargetPosLockOnDist_s))
                fieldAt<u8>(this, 0x40u) = 1u;
        }

        propagateTargetPos(cur_child, reinterpret_cast<u8*>(this) + 0x50u);
        return;
    }

    const bool is_attack_state =
        aiIsCurrentChildRaw(this, kAttackName) || aiIsCurrentChildRaw(this, kPostAttackName);

    if (is_attack_state) {
        if (botw::abi::call<s32>(0x02885f68u, this, reinterpret_cast<u8*>(this) + 0x68u) != 0 &&
            botw::abi::call<s32>(0x03396390u, reinterpret_cast<u8*>(this) + 0x68u) != 0 &&
            botw::abi::call<s32>(0x02885f78u, this, rawPtr(mTargetPos_d)) == 0) {
            const void* actor = rawPtr(mActor);
            const void* target_pos = rawPtr(mTargetPos_d);
            const f32 ax = static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u));
            const f32 az = static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u));
            const f32 dx = ax - static_cast<f32>(fieldAt<be<f32>>(target_pos, 0x00u));
            const f32 dz = az - static_cast<f32>(fieldAt<be<f32>>(target_pos, 0x08u));
            const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
            f32 inv = kZero;
            if (dist_sq > kZero)
                inv = invSqrtSandworm(dist_sq);
            const f32 dist = inv * dist_sq;
            if (dist > static_cast<f32>(*mRetryDist_s))
                copyRawVec3At(this, 0x5cu, target_pos, 0x00u, 0x04u, 0x08u);
        }

        if (aiIsCurrentChildRaw(this, kPostAttackName))
            propagateTargetPos(cur_child, reinterpret_cast<u8*>(this) + 0x5cu);
        return;
    }

    botw::abi::call<void>(0x02885b84u, this);
    if (botw::abi::call<s32>(0x02885f78u, this, rawPtr(mTargetPos_d)) != 0) {
        botw::GuestLocal<sead::SafeString> lost_key(kLostName);
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, lost_key.ptr()) == 1u)
            return;
        botw::abi::call<void>(0x02886044u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, kLostName)) {
        botw::abi::call<void>(0x02885c6cu, this);
        return;
    }

    propagateTargetPos(cur_child, rawPtr(mTargetPos_d));
}

void SandwormNoticeSound::loadParams_() {
    getStaticParam(&mRetryDist_s, "RetryDist");
    getStaticParam(&mTargetActorLockOnDist_s, "TargetActorLockOnDist");
    getStaticParam(&mTargetPosLockOnDist_s, "TargetPosLockOnDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02885744, &SandwormNoticeSound::construct);
BOTW_EXPORT(0x02887898, &SandwormNoticeSound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028858b4, &SandwormNoticeSound::init_);
BOTW_EXPORT(0x028860f8, &SandwormNoticeSound::calc_);
BOTW_EXPORT(0x02886c8c, &SandwormNoticeSound::loadParams_);

} // namespace uking::ai
