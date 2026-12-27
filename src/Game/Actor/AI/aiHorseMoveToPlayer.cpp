// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseMoveToPlayer.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using HorseMoveTargetBaseTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1010fa94u>;
using HorseMoveActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048688cu, 0x104868f0u, 0x1010faa4u>;

[[maybe_unused]] f32 horseQuietCopyF32(f32 v) { return static_cast<f32>(static_cast<f64>(v)); }

[[maybe_unused]] f32 horseQuietNan() {
    auto& guard = botw::global_at<be<u32>, 0x10485d38u>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    return horseQuietCopyF32(static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>()));
}

struct HorseMoveLinkEntry {
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_SIZE(HorseMoveLinkEntry, 0x0c);

struct HorseMoveActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(HorseMoveActorRef, 0x0c);

void* resolveTargetActor(const void* link_ptr, HorseMoveActorRef* out_ref) {
    out_ref->mFlag0 = 0u;
    out_ref->mActor = nullptr;
    out_ref->mFlag8 = 0u;

    const auto* link = reinterpret_cast<const HorseMoveLinkEntry*>(link_ptr);
    if (static_cast<s32>(link->mIndex) == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_ref, static_cast<void*>(nullptr));
        return nullptr;
    }

    void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mMgr));
    void* target_raw =
        botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mMgr), static_cast<s32>(link->mIndex),
                               static_cast<u32>(link->mFlag));
    void* resolved = nullptr;
    if (target_raw != nullptr) {
        void* target = dynamicCast<HorseMoveTargetBaseTypeNode>(target_raw, 0xe8u);
        resolved = botw::abi::call<void*>(0x031f9dc0u, out_ref, target);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
    return resolved;
}

} // namespace

void HorseMoveToPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags84 = 0u;
    HorseFollow::enter_(params);

    botw::GuestLocal<sead::Vector3f> pos{};
    pos->x = fieldAt<be<f32>>(rawPtr(mActor), 0x204u);
    pos->y = fieldAt<be<f32>>(rawPtr(mActor), 0x214u);
    pos->z = fieldAt<be<f32>>(rawPtr(mActor), 0x224u);
    void* nav_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046fe50u>());
    if (void* nav_sub = rawPtr(fieldAt<gptr<void>>(nav_mgr, 0x24u)); nav_sub != nullptr) {
        if (botw::abi::call<u32>(0x03483828u, nav_sub, pos.ptr()) != 0u) {
            botw::abi::call<void>(0x03484130u, nav_sub, pos.ptr());
            mFlags84 = static_cast<u8>(mFlags84 | 1u);
        }
    }

    void* nav_char = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (nav_char == nullptr) {
        setFailed();
    } else {
        botw::GuestLocal<HorseMoveActorRef> ref{};
        void* resolved = resolveTargetActor(rawPtr(mTargetActor_d), ref.ptr());
        const auto* link = reinterpret_cast<const HorseMoveLinkEntry*>(rawPtr(mTargetActor_d));
        if (static_cast<s32>(link->mIndex) == -1 || resolved == nullptr) {
            setFailed();
        } else {
            void* target_sub = botw::abi::call<void*>(0x030e3a9cu, ref.ptr());
            botw::GuestLocal<sead::Vector3f> target_pos{};
            target_pos->x = fieldAt<be<f32>>(target_sub, 0x0cu);
            target_pos->y = fieldAt<be<f32>>(target_sub, 0x1cu);
            target_pos->z = fieldAt<be<f32>>(target_sub, 0x2cu);
            fieldAt<be<f32>>(nav_char, 0x288u) = botw::global_at<be<f32>, 0x1010fab4u>();

            auto& flags1d4 = fieldAt<be<u32>>(nav_char, 0x1d4u);
            flags1d4 = static_cast<u32>(flags1d4) | 0x04000000u;
            flags1d4 = static_cast<u32>(flags1d4) | 0x08000000u;
            botw::abi::call<void>(0x034677a4u, nav_char, 3000u);
            const f32 zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x1010fab8u>());
            botw::abi::call<void>(0x03467784u, nav_char, zero_f);

            void* lock_obj = reinterpret_cast<u8*>(nav_char) + 0x198u;
            botw::abi::call<void>(0x030bb668u, lock_obj);
            flags1d4 = static_cast<u32>(flags1d4) | 0x00010000u;
            flags1d4 = static_cast<u32>(flags1d4) & 0xffdfefffu;
            fieldAt<u8>(nav_char, 0x248u) = 0u;

            const f32 qnan = horseQuietNan();
            fieldAt<be<f32>>(nav_char, 0x15cu) = qnan;
            fieldAt<be<f32>>(nav_char, 0x160u) = qnan;
            fieldAt<be<f32>>(nav_char, 0x164u) = qnan;
            fieldAt<be<f32>>(nav_char, 0x1f0u) = zero_f;
            fieldAt<be<f32>>(nav_char, 0x170u) = qnan;
            fieldAt<be<f32>>(nav_char, 0x1f4u) = zero_f;
            fieldAt<be<f32>>(nav_char, 0x16cu) = qnan;
            fieldAt<be<f32>>(nav_char, 0x1f8u) = zero_f;
            fieldAt<be<f32>>(nav_char, 0x168u) = qnan;
            fieldAt<be<f32>>(nav_char, 0x280u) = zero_f;
            fieldAt<u8>(nav_char, 0x197u) = 0u;
            botw::abi::call<void>(0x030bb69cu, lock_obj);
            botw::abi::call<void>(0x034676b4u, nav_char, target_pos.ptr());
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    if (void* horse = dynamicCast<HorseMoveActorTypeNode>(rawPtr(mActor), 0xe8u);
        horse != nullptr) {
        auto& hflags = fieldAt<be<u32>>(horse, 0x7b0u);
        hflags = static_cast<u32>(hflags) | 1u;
    }

    if (void* comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u); comp != nullptr)
        fieldAt<be<u32>>(comp, 0xbcu) = 0u;

    aiChangeChildRaw(this, rodataStr<0x1010fabcu>("Wait"), nullptr);
}

void HorseMoveToPlayer::calc_() {
    void* nav_char = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (nav_char == nullptr) {
        setFailed();
        return;
    }

    const f32 zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x1010fab8u>());
    if (aiIsCurrentChildRaw(this, rodataStr<0x1010fb24u>("Wait"))) {
        void* lock_obj = reinterpret_cast<u8*>(nav_char) + 0x198u;
        botw::abi::call<void>(0x030bb668u, lock_obj);
        const u32 status = fieldAt<u8>(nav_char, 0x248u);
        botw::abi::call<void>(0x030bb69cu, lock_obj);

        if (status == 0u)
            return;
        if (status == 1u) {
            const f32 vx = static_cast<f32>(fieldAt<be<f32>>(nav_char, 0x1f0u));
            const f32 vy = static_cast<f32>(fieldAt<be<f32>>(nav_char, 0x1f4u));
            const f32 vz = static_cast<f32>(fieldAt<be<f32>>(nav_char, 0x1f8u));
            const f32 sq_len = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
            if (sq_len > zero_f) {
                const f32 inv = invSqrt(sq_len);
                botw::GuestLocal<sead::Vector3f> dir{};
                dir->x = vx * inv;
                dir->y = vy * inv;
                dir->z = vz * inv;
                const f32 len = sq_len * inv;
                if (len == zero_f) {
                    mFlags84 = static_cast<u8>(mFlags84 | 2u);
                } else {
                    botw::GuestLocal<LocalStorage<0x684u>> inline_pack{};
                    botw::abi::call<void>(0x0420cbd8u, inline_pack.ptr(), 0x20u, 0x34u,
                                          0x026b7550u);
                    fieldAt<be<u32>>(inline_pack.ptr(), 0x680u) = 0u;
                    botw::GuestLocal<sead::SafeString> key(
                        sead::SafeString::fromGuestAddr(0x1010fae4u));
                    botw::abi::call<void>(0x030ec7dcu, inline_pack.ptr(), dir.ptr(), key.ptr(),
                                          0xffffffffu);
                    aiChangeChildRaw(
                        this, rodataStr<0x1010fadcu>("Turn"),
                        reinterpret_cast<ksys::act::ai::InlineParamPack*>(inline_pack.ptr()));
                    botw::abi::call<void>(0x0420cd64u, inline_pack.ptr(), 0x20u, 0x34u, 0x026b75ecu,
                                          0u, 0u);
                    mFlags84 = static_cast<u8>(mFlags84 | 2u);
                }
            } else {
                mFlags84 = static_cast<u8>(mFlags84 | 2u);
            }
        } else if (status == 3u) {
            setFailed();
            return;
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010fadcu>("Turn"))) {
        const auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
        if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
            return;
    }

    void* comp130 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u);

    auto updateTailFlags = [&]() {
        u8 flags = static_cast<u8>(mFlags84 & ~0x02u);
        if ((flags & 0x04u) != 0u)
            flags = static_cast<u8>(flags | 0x08u);
        else
            flags = static_cast<u8>(flags & ~0x08u);
        if ((static_cast<u32>(fieldAt<be<u32>>(nav_char, 0x1d4u)) & 0x41000u) != 0u)
            flags = static_cast<u8>(flags | 0x04u);
        else
            flags = static_cast<u8>(flags & ~0x04u);
        mFlags84 = flags;
    };

    if (!aiIsCurrentChildRaw(this, rodataStr<0x1010faf4u>("Move"))) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1010fb0cu>("Stop"))) {
            const auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
            if (aiIsChildFinished(child))
                setFinished();
            if (comp130 != nullptr) {
                fieldAt<be<u32>>(comp130, 0xb8u) = 0u;
                fieldAt<be<u32>>(comp130, 0xbcu) = 2u;
            }
        }
        botw::abi::call<void>(0x026b3ad4u, this);
        updateTailFlags();
        return;
    }

    f32 dist_sq = static_cast<f32>(botw::global_at<be<f32>, 0x1010fad8u>());
    const f32 self_x = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x204u));
    const f32 self_z = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x224u));
    {
        botw::GuestLocal<HorseMoveActorRef> ref{};
        if (resolveTargetActor(rawPtr(mTargetActor_d), ref.ptr()) != nullptr) {
            void* target_sub = botw::abi::call<void*>(0x030e3a9cu, ref.ptr());
            const f32 dz = self_z - static_cast<f32>(fieldAt<be<f32>>(target_sub, 0x2cu));
            const f32 dx = self_x - static_cast<f32>(fieldAt<be<f32>>(target_sub, 0x0cu));
            dist_sq = std::fmaf(dx, dx, dz * dz);
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    const auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        const f32 nav_dist_sq =
            botw::abi::call<f32>(0x03c6fcc8u, reinterpret_cast<u8*>(nav_char) + 0x15cu,
                                 reinterpret_cast<u8*>(nav_char) + 0x168u);
        bool interrupted_ok = false;
        if (!(dist_sq < zero_f)) {
            const f32 limit = static_cast<f32>(*mDistanceSuccessEndIfInterrupted_s);
            if (dist_sq < limit * limit)
                interrupted_ok = true;
        }
        const f32 succ_dist = static_cast<f32>(*mDistanceSuccessEnd_s);
        if ((mFlags84 & 8u) != 0u ||
            (static_cast<u32>(fieldAt<be<u32>>(nav_char, 0x1d4u)) & 0x40000000u) != 0u ||
            !(nav_dist_sq < succ_dist * succ_dist)) {
            if (interrupted_ok)
                setFinished();
            else
                setFailed();
        }
        botw::abi::call<void>(0x026b3ad4u, this);
        updateTailFlags();
        return;
    }

    if (comp130 != nullptr) {
        const f32 reset_dist = static_cast<f32>(*mDistanceResetGearInput_s);
        if (dist_sq < zero_f || !(dist_sq < reset_dist * reset_dist))
            fieldAt<be<u32>>(comp130, 0xbcu) = 0u;
    }
    botw::abi::call<void>(0x026b3ad4u, this);
    updateTailFlags();
}

void HorseMoveToPlayer::leave_() {
    botw::abi::call<void>(0x026b3da4u, this);

    if (void* horse = dynamicCast<HorseMoveActorTypeNode>(rawPtr(mActor), 0xe8u);
        horse != nullptr) {
        auto& flags = fieldAt<be<u32>>(horse, 0x7b0u);
        flags = static_cast<u32>(flags) & ~1u;
    }

    if (void* comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u); comp != nullptr)
        fieldAt<be<u32>>(comp, 0xbcu) = 0u;

    if (void* nav_char = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u); nav_char != nullptr) {
        botw::abi::call<void>(0x034677a4u, nav_char, 0);
        auto& flags = fieldAt<be<u32>>(nav_char, 0x1d4u);
        flags = static_cast<u32>(flags) & ~0x04000000u;
        flags = static_cast<u32>(flags) & ~0x08000000u;
        fieldAt<be<f32>>(nav_char, 0x288u) = 0.0f;
    }

    if ((fieldAt<u8>(this, 0x84u) & 1u) != 0u) {
        void* nav_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046fe50u>());
        if (void* nav_sub = rawPtr(fieldAt<gptr<void>>(nav_mgr, 0x24u)); nav_sub != nullptr)
            botw::abi::call<void>(0x034842a4u, nav_sub);
    }
}

void HorseMoveToPlayer::loadParams_() {
    botw::abi::call<void>(0x026b40f0u, this); // uking::ai::HorseFollow::loadParams_
    getStaticParam(&mDistanceSuccessEndIfInterrupted_s, "DistanceSuccessEndIfInterrupted");
    getStaticParam(&mDistanceResetGearInput_s, "DistanceResetGearInput");
}

bool HorseMoveToPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026b37ccu, this, heap);
}

bool HorseMoveToPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5c4u, 0x1048c5c0u, 0x1010fa84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2b4u, 0x1048b2b8u, 0x1010fa74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010fa64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010fa54u>>(type);
}

BOTW_EXPORT(0x026b65e8, &HorseMoveToPlayer::enter_);
BOTW_EXPORT(0x026b69fc, &HorseMoveToPlayer::calc_);
BOTW_EXPORT(0x026b7178, &HorseMoveToPlayer::leave_);
BOTW_EXPORT(0x026b72f0, &HorseMoveToPlayer::loadParams_);

BOTW_EXPORT(0x026b6590, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026b3778u>);
BOTW_EXPORT(0x026b65e4, &HorseMoveToPlayer::init_);
BOTW_EXPORT(0x026b76a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026b76f8, &HorseMoveToPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
