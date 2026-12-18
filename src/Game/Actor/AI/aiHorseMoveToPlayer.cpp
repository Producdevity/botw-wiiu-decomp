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

} // namespace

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

BOTW_EXPORT(0x026b7178, &HorseMoveToPlayer::leave_);
BOTW_EXPORT(0x026b72f0, &HorseMoveToPlayer::loadParams_);

BOTW_EXPORT(0x026b6590, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026b3778u>);
BOTW_EXPORT(0x026b65e4, &HorseMoveToPlayer::init_);
BOTW_EXPORT(0x026b76a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026b76f8, &HorseMoveToPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
