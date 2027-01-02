// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMotorcycleRoot.h"

#include <atomic>
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {
namespace {

using MotorcycleActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10486d90u, 0x10486d94u, 0x10129ab0u>;

constexpr u32 kMotoMgrAddr = 0x104637c0u;
constexpr u32 kPlayerHolderAddr = 0x10463f38u;
constexpr u32 kWorldMgrAddr = 0x1047be88u;
constexpr u32 kVfrAddr = 0x1047c258u;
constexpr u32 kVfrSlotTableAddr = 0x1054aba0u;

constexpr u8 kMotoStateIdle = 0u;
constexpr u8 kMotoStateAppearPending = 1u;
constexpr u8 kMotoStateDisappearingForRespawn = 2u;
constexpr u8 kMotoStateDisappearNow = 3u;
constexpr u8 kMotoStateAppearing = 4u;

constexpr u8 kMotoFlagInitStateDone = 0x01u;
constexpr u8 kMotoFlagRidingFailed = 0x02u;
constexpr u8 kMotoFlagDemoRequested = 0x04u;
constexpr u8 kMotoFlagDisappearing = 0x20u;

constexpr f32 kMaxOpenAnimDistance = 1000.0f;

struct MotoMgrView {
    BOTW_PAD(0x00, 0x20);
    be<f32> mField20{};
    BOTW_PAD(0x24, 0xda);
    u8 mFieldFE{};
    u8 mFieldFF{};
    u8 mField100{};
};
BOTW_CHECK_OFFSET(MotoMgrView, mField20, 0x20);
BOTW_CHECK_OFFSET(MotoMgrView, mFieldFE, 0xfe);
BOTW_CHECK_OFFSET(MotoMgrView, mFieldFF, 0xff);
BOTW_CHECK_OFFSET(MotoMgrView, mField100, 0x100);

void atomicAndMotoU32(be<u32>& target, u32 mask) {
    static_assert(sizeof(target) == sizeof(u32));
    static_assert(alignof(be<u32>) >= std::atomic_ref<u32>::required_alignment);
    const u32 mask_be = std::bit_cast<u32>(be<u32>(mask));
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(&target))
        .fetch_and(mask_be, std::memory_order_acq_rel);
}

f32 getMotoVfrDeltaTime() {
    auto* vfr = rawPtr(botw::global_at<gptr<u8>, kVfrAddr>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot =
        static_cast<u32>(*botw::guest_to_host<be<u32>>(kVfrSlotTableAddr + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], kVfrSlotTableAddr>()[core_id])
                       : 0u;
#endif
    const u32 offset = (slot < 3u) ? (0xc0u + slot * 4u) : 0xc0u;
    const auto* dt_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(vfr, offset));
    return static_cast<f32>(*dt_ptr);
}

bool isMotoChildName(const sead::SafeString& current, const sead::SafeString& target) {
    return current.isEqual(target);
}

void triggerMotoDisappear(MotorcycleRoot* self, u8* state_obj, u32 name_global_addr) {
#if BOTW_GUEST_LAYOUT
    void* name_ptr = botw::guest_to_host<void>(name_global_addr);
#else
    (void)name_global_addr;
    sead::SafeString empty_name("");
    void* name_ptr = &empty_name;
#endif
    botw::abi::call<void>(0x027700c0u, self, state_obj, name_ptr);
}

} // namespace

bool MotorcycleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccdcu, 0x1048cce0u, 0x10129a80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c5ecu, 0x1048c5f0u, 0x10129a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10129a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129a50u>>(type);
}

bool MotorcycleRoot::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x026c0b10u, this, heap);
}

void MotorcycleRoot::calc_() {
    auto* moto_actor = dynamicCast<MotorcycleActorTypeNode>(rawPtr(mActor), 0xe8u);
    auto* state_obj = virtualCall<u8*>(rawPtr(mActor), 0xe8u, 132u);
    auto* mgr = rawPtr(botw::global_at<gptr<MotoMgrView>, kMotoMgrAddr>());
    botw::abi::call<void>(0x0276f870u, this);
    auto* current_child = vcallGetCurrentChild();
    if (!moto_actor || !state_obj || !current_child) {
        botw::abi::call<void>(0x026c0d14u, this);
        return;
    }

    if ((mFlags & kMotoFlagDemoRequested) != 0u) {
        return;
    }

    if ((mFlags & kMotoFlagInitStateDone) == 0u &&
        (static_cast<u32>(fieldAt<be<u32>>(state_obj, 0x08u)) & 0x40u) != 0u) {
        botw::abi::call<void>(0x0209c964u, moto_actor);
        botw::abi::call<void>(0x0209c2a0u, moto_actor, 1u);
        mFlags = static_cast<u8>(mFlags | kMotoFlagInitStateDone);
    }

    botw::abi::call<void>(0x0276fe24u, this, moto_actor, state_obj, mgr);

#if BOTW_GUEST_LAYOUT
    const char* raw_child_name = botw::abi::call<const char*>(0x030ea5e4u, current_child);
#else
    const char* raw_child_name = current_child->getName();
#endif
    botw::GuestLocal<sead::SafeString> child_name(raw_child_name);
    if (mgr && botw::abi::call<bool>(0x02a33ebcu, mgr, rawPtr(mActor))) {
        mgr->mFieldFE = 1u;
    }
    mFlags = static_cast<u8>(mFlags & ~kMotoFlagDisappearing);

    botw::GuestLocal<sead::SafeString> disappear_name(
        rodataStr<0x10129d78u>("\346\266\210\345\244\261"));
    if (isMotoChildName(*child_name, *disappear_name)) {
        if (aiIsChildFinished(current_child) || aiIsChildFailed(current_child)) {
            if (mState == kMotoStateDisappearingForRespawn) {
                botw::abi::call<void>(0x0276fa44u, this, state_obj);
                mState = kMotoStateAppearing;
            } else {
                botw::abi::call<void>(0x03797a04u, rawPtr(mActor), 1u, 0u, 0u);
            }
        }
        mgr->mFieldFE = 0u;
        mFlags = static_cast<u8>(mFlags | kMotoFlagDisappearing);
        return;
    }

    if (rawPtr(mModelWarpEffectFrames_d) != nullptr) {
        const f32 dt = getMotoVfrDeltaTime();
        const f32 frames = static_cast<f32>(*rawPtr(mModelWarpEffectFrames_d));
        const f32 cur_alpha = static_cast<f32>(fieldAt<be<f32>>(moto_actor, 0x340u));
        const f32 next_alpha = cur_alpha - (dt / frames);
        if (next_alpha > 0.0f) {
            botw::abi::call<void>(0x037b13c8u, moto_actor, next_alpha);
        } else {
            botw::abi::call<void>(0x037b13c8u, moto_actor, 0.0f);
            mModelWarpEffectFrames_d = nullptr;
        }
    }

    botw::GuestLocal<sead::SafeString> fall_name(
        rodataStr<0x10129d80u>("\350\273\242\345\200\222"));
    if (isMotoChildName(*child_name, *fall_name)) {
        if (aiIsChildFinished(current_child) || aiIsChildFailed(current_child)) {
            triggerMotoDisappear(this, state_obj, 0x104e39b8u);
        }
        mgr->mFieldFE = 0u;
        mFlags = static_cast<u8>(mFlags | kMotoFlagDisappearing);
        return;
    }

    botw::GuestLocal<sead::SafeString> appear_name(
        rodataStr<0x10129d88u>("\345\207\272\347\217\276"));
    if (isMotoChildName(*child_name, *appear_name)) {
        if (aiIsChildFinished(current_child) || aiIsChildFailed(current_child)) {
            if (mState == kMotoStateAppearing) {
                mState = kMotoStateIdle;
            }
            if (static_cast<f32>(fieldAt<be<f32>>(moto_actor, 0x340u)) > 0.0f) {
                botw::GuestLocal<sead::SafeString> warp_frames_key(
                    rodataStr<0x10129d98u>("ModelWarpEffectFrames"));
                botw::abi::call<bool>(0x030e9be0u, current_child, &mModelWarpEffectFrames_d,
                                      warp_frames_key.ptr());
            }
            botw::abi::call<void>(0x0277021cu, this);
            botw::abi::call<void>(0x0331e264u, state_obj);
            atomicAndMotoU32(fieldAt<be<u32>>(state_obj, 0x00u), ~0x200u);
            mFlags = static_cast<u8>(mFlags & ~0x08u);
            botw::abi::call<void>(0x026c0b58u, this, 0u);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> riding_name(rodataStr<0x10129db0u>(
        "\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\351\250\216\344\271\227"));
    const bool is_riding = isMotoChildName(*child_name, *riding_name);
    if (mgr) {
        if (is_riding && (static_cast<u32>(fieldAt<be<u32>>(state_obj, 0x08u)) & 0x08u) != 0u &&
            botw::abi::call<bool>(0x02a33ebcu, mgr, rawPtr(mActor)) &&
            botw::abi::call<bool>(0x02770274u, this)) {
            triggerMotoDisappear(this, state_obj, 0x104e39b0u);
            mgr->mFieldFF = 1u;
            botw::GuestLocal<be<u32>> reset_arg(0u);
            virtualCall<void>(state_obj, 0x24u, 6u, reset_arg.ptr());
            botw::abi::call<void>(0x0209bd28u, moto_actor);
            return;
        }
        if (botw::abi::call<bool>(0x02a33ebcu, mgr, rawPtr(mActor)) && mgr->mField100 != 0u) {
            triggerMotoDisappear(this, state_obj, 0x104e39b0u);
            mgr->mFieldFF = 1u;
            botw::GuestLocal<be<u32>> reset_arg(0u);
            virtualCall<void>(state_obj, 0x24u, 6u, reset_arg.ptr());
            botw::abi::call<void>(0x0209bd28u, moto_actor);
            return;
        }
    }

    if (aiIsChildChangeable(current_child)) {
        const f32 water_rate = static_cast<f32>(fieldAt<be<f32>>(moto_actor, 0x478u));
        const f32 water_limit = static_cast<f32>(*rawPtr(mInWaterRateForDisappear_s));
        if (water_rate > water_limit) {
            triggerMotoDisappear(this, state_obj, 0x104e39c0u);
            return;
        }

        botw::GuestLocal<sead::Vector3f> pos(actorPosition(moto_actor));
        if (mgr && !botw::abi::call<bool>(0x02a329a0u, mgr, pos.ptr(), 0u)) {
            triggerMotoDisappear(this, state_obj, 0x104e39b0u);
            return;
        }

        const auto* player_pos = botw::abi::call<const sead::Vector3f*>(
            0x02d49f40u, rawPtr(botw::global_at<gptr<u8>, kPlayerHolderAddr>()));
        const f32 dz = static_cast<f32>(pos->z) - static_cast<f32>(player_pos->z);
        const f32 dx = static_cast<f32>(pos->x) - static_cast<f32>(player_pos->x);
        const f32 dist_limit = static_cast<f32>(*rawPtr(mDistanceToPlayerForDisappear_s));
        const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
        if (dist_sq > dist_limit * dist_limit) {
            triggerMotoDisappear(this, state_obj, 0x104e39b0u);
            return;
        }

        if (botw::abi::call<bool>(0x027702d4u, this, moto_actor) ||
            botw::abi::call<bool>(0x0209c874u, moto_actor)) {
            triggerMotoDisappear(this, state_obj, 0x104e39b8u);
            return;
        }

        const u32 flags_b78 = static_cast<u32>(fieldAt<be<u32>>(moto_actor, 0xb78u));
        const u32 flags_b7c = static_cast<u32>(fieldAt<be<u32>>(moto_actor, 0xb7cu));
        if ((flags_b78 & 0x08u) != 0u) {
            triggerMotoDisappear(this, state_obj, 0x104e39b8u);
            return;
        }
        if (((flags_b78 & 0x04u) != 0u &&
             (static_cast<u32>(fieldAt<be<u32>>(state_obj, 0x00u)) & 0xffu) == 0u) ||
            (flags_b78 & 0x10u) != 0u) {
            triggerMotoDisappear(this, state_obj, 0x104e39b8u);
            return;
        }

        auto* world_mgr = rawPtr(botw::global_at<gptr<u8>, kWorldMgrAddr>());
        if (world_mgr && static_cast<u32>(fieldAt<be<u32>>(world_mgr, 0x45cu)) > 6u) {
            auto* fog_mgr =
                rawPtr(fieldAt<gptr<u8>>(rawPtr(fieldAt<gptr<u8>>(world_mgr, 0x464u)), 0x18u));
            if (fog_mgr && static_cast<f32>(fieldAt<be<f32>>(fog_mgr, 0x3ce8cu)) >
                               static_cast<f32>(*rawPtr(mForestFogRatioForDisappear_s))) {
                triggerMotoDisappear(this, state_obj, 0x104e39b0u);
                return;
            }
        }

        bool riding_failed = false;
        if ((flags_b7c & 0x300u) != 0u &&
            (static_cast<u32>(fieldAt<be<u32>>(state_obj, 0x00u)) & 0xffu) == 0u) {
            if (!isMotoChildName(*child_name, *fall_name)) {
                botw::abi::call<void>(0x02770390u, this, state_obj);
                return;
            }
            if (aiIsChildFailed(current_child) && isMotoChildName(*child_name, *riding_name)) {
                riding_failed = true;
            }
        } else {
            if (aiIsChildFailed(current_child) && isMotoChildName(*child_name, *riding_name)) {
                riding_failed = true;
            }
        }

        if (riding_failed) {
            mFlags = static_cast<u8>(mFlags | kMotoFlagRidingFailed);
        }
        if ((mFlags & kMotoFlagRidingFailed) != 0u) {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<u8>>(moto_actor, 0x9dcu)), 0x129u) != 0u ||
                fieldAt<u8>(rawPtr(fieldAt<gptr<u8>>(moto_actor, 0x9e0u)), 0x129u) != 0u ||
                (static_cast<u32>(fieldAt<be<u32>>(moto_actor, 0xb78u)) & 0x1u) != 0u ||
                static_cast<f32>(fieldAt<be<f32>>(moto_actor, 0x478u)) > 0.0f) {
                triggerMotoDisappear(this, state_obj, 0x104e39b8u);
            }
        }

        switch (mState) {
        case kMotoStateAppearPending:
            triggerMotoDisappear(this, state_obj, 0x104e39b0u);
            mState = kMotoStateDisappearingForRespawn;
            if (mgr && botw::abi::call<bool>(0x02a33ebcu, mgr, rawPtr(mActor))) {
                mgr->mFieldFE = 1u;
            }
            break;
        case kMotoStateDisappearNow:
            botw::abi::call<void>(0x0276fa44u, this, state_obj);
            mState = kMotoStateAppearing;
            break;
        default:
            break;
        }
    }

    auto* as_ctrl = rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u));
    const bool is_carried = botw::abi::call<bool>(0x0276fd5cu, moto_actor);
    const char* target_as_name =
        ((!mgr || static_cast<f32>(mgr->mField20) < kMaxOpenAnimDistance) && is_carried)
            ? rodataStr<0x10129d90u>("Open")
            : rodataStr<0x10129d70u>("Close");
    botw::GuestLocal<sead::SafeString> target_as(target_as_name);
    auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
    if (!cur_as->isEqual(*target_as)) {
        botw::abi::call<void>(0x0370dcf8u, rawPtr(fieldAt<gptr<u8>>(rawPtr(mActor), 0x394u)),
                              target_as.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);
    }

    botw::abi::call<void>(0x02770404u, this, moto_actor, state_obj, mgr);
    botw::abi::call<void>(0x027704e0u, this, moto_actor, state_obj);

    if (mState == kMotoStateIdle) {
        botw::GuestLocal<sead::SafeString> not_ridden_name(
            rodataStr<0x10129dc8u>("\351\250\216\344\271\227\347\204\241\343\201\227"));
        if (isMotoChildName(*child_name, *not_ridden_name)) {
            botw::abi::call<void>(0x0277090cu, this, moto_actor, state_obj);
        }
    }

    botw::abi::call<void>(0x026c0d14u, this);
}

void MotorcycleRoot::leave_() {
    botw::abi::call<void>(0x026c0db4u, this);
    auto* mgr = rawPtr(botw::global_at<gptr<MotoMgrView>, kMotoMgrAddr>());
    if (mgr && botw::abi::call<bool>(0x02a33ebcu, mgr, rawPtr(mActor)))
        mgr->mField100 = 0u;
    mgr->mFieldFE = 1u;
}

void MotorcycleRoot::loadParams_() {
    botw::abi::call<void>(0x026c0db8u, this); // base::loadParams_
    getStaticParam(&mInWaterRateForDisappear_s, "InWaterRateForDisappear");
    getStaticParam(&mDistanceToPlayerForDisappear_s, "DistanceToPlayerForDisappear");
    getStaticParam(&mNoiseEnergyEmpty_s, "NoiseEnergyEmpty");
    getStaticParam(&mNoiseNotRidden_s, "NoiseNotRidden");
    getStaticParam(&mNoiseThrottleClose_s, "NoiseThrottleClose");
    getStaticParam(&mNoiseThrottleOpen_s, "NoiseThrottleOpen");
    getStaticParam(&mForestFogRatioForDisappear_s, "ForestFogRatioForDisappear");
}

BOTW_EXPORT(0x02772bb0, &MotorcycleRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0276f818, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026c0abcu>);
BOTW_EXPORT(0x0276f86c, &MotorcycleRoot::init_);
BOTW_EXPORT(0x02770a14, &MotorcycleRoot::calc_);
BOTW_EXPORT(0x02771b1c, &MotorcycleRoot::leave_);
BOTW_EXPORT(0x02771b84, &MotorcycleRoot::loadParams_);

} // namespace uking::ai
