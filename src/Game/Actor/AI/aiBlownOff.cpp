// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBlownOff.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
using BlownOffActorRtti = sead::RuntimeTypeInfo::TypeNode<0x10486330u, 0x10486334u, 0x100d4e34u>;

constexpr u32 kFnChangeToGetUpFrozen = 0x02514fe0u;
constexpr u32 kFnChangeToFrozenBreak = 0x02514fccu;
constexpr u32 kFnCheckWaterDrown = 0x02515214u;
constexpr u32 kFnChangeToDrown = 0x0251529cu;
constexpr u32 kFnChangeToFrozen = 0x025152ecu;
constexpr u32 kFnDeleteActor = 0x0294ba9cu;
constexpr u32 kFnAsinF = 0x04211088u;

void* castBlownOffActor(void* actor) { return dynamicCast<BlownOffActorRtti>(actor, 0xe8u); }

bool isActorInWater(void* actor) {
    return virtualCall<u32>(actor, 0xe8u, 150u, 7u) != 0u ||
           virtualCall<u32>(actor, 0xe8u, 150u, 8u) != 0u;
}
#endif

} // namespace

void BlownOff::calc_() {
#if BOTW_GUEST_LAYOUT
    const char* const kGetUp =
        rodataStr<0x100d4ebcu>("\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a");
    const char* const kFrozen = rodataStr<0x100d4eacu>("\xe5\x87\x8d\xe7\xb5\x90");
    const char* const kDrown = rodataStr<0x100d4eb4u>("\xe6\xb0\xb4\xe6\xad\xbb");
    const char* const kGetUpFrozen = rodataStr<0x100d4eccu>(
        "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a\xe5\x87\x8d\xe7\xb5\x90");

    if (aiIsCurrentChildRaw(this, kGetUp)) {
        void* const actor = castBlownOffActor(rawPtr(mActor));
        if (actor != nullptr && virtualCall<u32>(actor, 0xe8u, 150u, 3u) != 0u &&
            !aiIsCurrentChildRaw(this, kFrozen)) {
            botw::abi::call<void>(kFnChangeToGetUpFrozen, this, 0u);
            return;
        }
    }

    auto* child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x100d4e7cu>());
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, kDrown)) {
            botw::abi::call<void>(kFnDeleteActor, rawPtr(mActor), 0u);
            return;
        }
        if (aiIsCurrentChildRaw(this, kGetUp)) {
            aiSetFinished(this);
            return;
        }
        if (botw::abi::call<u32>(kFnCheckWaterDrown, this) != 0u) {
            botw::abi::call<void>(kFnChangeToDrown, this, 0u);
            return;
        }

        void* const actor = castBlownOffActor(rawPtr(mActor));
        if (actor != nullptr) {
            const f32 drown_depth = static_cast<f32>(*rawPtr(mDrownDepth_s));
            if (!(drown_depth < zero) && isActorInWater(actor)) {
                botw::abi::call<void>(kFnChangeToDrown, this, 0u);
                return;
            }
            if (virtualCall<u32>(actor, 0xe8u, 150u, 3u) != 0u) {
                botw::abi::call<void>(kFnChangeToFrozen, this, 0u);
                return;
            }
        }

        if (fieldAt<u8>(rawPtr(mIsForceGetUp_s), 0u) != 0u) {
            virtualCall<void>(this, 0x0cu, 33u, 0u);
            return;
        }

        const f32 upper = static_cast<f32>(botw::global_at<be<f32>, 0x100d4e9cu>());
        const f32 lower = static_cast<f32>(botw::global_at<be<f32>, 0x100d4ea0u>());
        const f32 pos_eps = static_cast<f32>(botw::global_at<be<f32>, 0x100d4ea4u>());
        const f32 neg_eps = static_cast<f32>(botw::global_at<be<f32>, 0x100d4ea8u>());
        f32 front_y = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x210u));
        if (front_y < lower) {
            front_y = lower;
        } else if (front_y > upper) {
            front_y = upper;
        }
        const f32 abs_angle = std::fabs(botw::abi::call<f32>(kFnAsinF, front_y));
        if (!(neg_eps > abs_angle) && !(abs_angle > pos_eps)) {
            aiSetFinished(this);
            return;
        }
        virtualCall<void>(this, 0x0cu, 33u, 0u);
        return;
    }

    child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    if (!aiIsChildChangeable(child)) {
        return;
    }

    if ((aiIsCurrentChildRaw(this, kFrozen) || aiIsCurrentChildRaw(this, kGetUpFrozen)) &&
        botw::abi::call<u32>(kFnCheckWaterDrown, this) != 0u) {
        botw::abi::call<void>(kFnChangeToDrown, this, 0u);
        return;
    }

    if (fieldAt<u8>(rawPtr(mIsIceBreak_s), 0u) != 0u && aiIsCurrentChildRaw(this, kFrozen)) {
        void* const sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
        if (sub != nullptr && virtualCall<u32>(sub, 0x1cu, 7u) == 23u) {
            botw::abi::call<void>(kFnChangeToFrozenBreak, this, 0u);
            return;
        }
    }

    void* const actor = castBlownOffActor(rawPtr(mActor));
    if (actor == nullptr) {
        return;
    }
    const f32 drown_depth = static_cast<f32>(*rawPtr(mDrownDepth_s));
    if (!(drown_depth < zero) && isActorInWater(actor) && !aiIsCurrentChildRaw(this, kDrown)) {
        botw::abi::call<void>(kFnChangeToDrown, this, 0u);
        return;
    }
    if (virtualCall<u32>(actor, 0xe8u, 150u, 3u) != 0u && !aiIsCurrentChildRaw(this, kFrozen) &&
        !aiIsCurrentChildRaw(this, kGetUpFrozen)) {
        botw::abi::call<void>(kFnChangeToFrozen, this, 0u);
    }
#endif
}

void BlownOff::loadParams_() {
    getStaticParam(&mDrownDepth_s, "DrownDepth");
    getStaticParam(&mIsForceGetUp_s, "IsForceGetUp");
    getStaticParam(&mIsIceBreak_s, "IsIceBreak");
}

bool BlownOff::init_(sead::Heap* heap) { return true; }

void BlownOff::leave_() {}

bool BlownOff::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b64cu, 0x1048b650u, 0x100d4e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d4df4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d4de4u>>(type);
}

BOTW_EXPORT(0x025152fc, &BlownOff::calc_);
BOTW_EXPORT(0x02515b88, &BlownOff::loadParams_);

BOTW_EXPORT(0x02514fc4, &BlownOff::init_);
BOTW_EXPORT(0x02515b84, &BlownOff::leave_);
BOTW_EXPORT(0x02515eb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02515efc, &BlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02515fb8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

BOTW_EXPORT(0x02514f38, (&constructAiZero<BlownOff, kAiCtor, 0x100d4f20u>));

} // namespace uking::ai
